# NOR loader

The 2.0.5 loader (`apple-loader.bin`) is the plaintext body of the NOR primary image. Every NOR module differs from 2.0.4, so 2.0.4 module offsets do not apply.

## NOR image

The BootROM is mapped at 0x20000000. It reads the primary image from the SPI NOR flash:

| Flash offset | Content |
|---|---|
| 0x8000 | 0x800-byte image header |
| 0x8800 | image body, its length from the header, read to `IRAM_BASE` |

The header fields the BootROM checks:

| Offset | Field |
|---|---|
| 0x0 | `8702` |
| 0x4 | three bytes copied to BootROM state |
| 0x7 | image type, 1 to 4 |
| 0x8 | entry point, an offset into the body, at most the rounded body length |
| 0xc | body length, rounded up to 16 |
| 0x10 | types 1 and 2: body digest. Types 3 and 4: stored length, at least the rounded body plus 0x300 |
| 0x14 | types 3 and 4: certificate offset from the body start, at least the rounded body plus 0x80, 16-aligned |
| 0x18 | types 3 and 4: certificate length |
| 0x40 | digest of the first 0x40 header bytes |

A digest is the first 16 bytes of the SHA-1, encrypted with the AES key of the processing mode; the IV is zero. The 0x80-byte signature of types 3 and 4 follows the body, whose length is rounded up to 16.

## Image types

The BootROM's image function takes a processing mode. The mode sets which image types it accepts and which AES key it uses.

| Mode | Type | Body | Key selector | Check |
|---|---|---|---|---|
| 1 | 1 | AES encrypted | 2 | header digest, and the digest of the decrypted body |
| 1 | 2 | plain | 2 | header digest, and the digest of the body |
| 2 | 3 | AES encrypted | 1 | header digest, and a signature over the 0x800 header and the encrypted body |
| 2 | 4 | plain | 1 | header digest, and a signature over the 0x800 header and the body |

The header digest uses the mode's key selector. On types 2 and 4 the body stays plain, so the key serves the digests alone.

For the image in NOR the BootROM tries mode 1 first, then mode 2. The ROM module publishes the image services to the other drivers. The service that takes a header and a body always uses mode 2, so an image loaded through it has to be type 3 or 4. A second service, the BootROM USB receive path, checks the image with mode 2 only when bit 3 of its flags argument is set, and otherwise accepts an image of any type.

The key selector is a separate argument of the AES code, in the BootROM and in the Aes module. It is written to the key-selector register at offset 0x6c of the AES block at 0x38c00000.

| Selector | Key |
|---|---|
| 0 | the key the caller passes |
| 1 | hardware key, GKEY in Rockbox |
| 2 | hardware key, UKEY in Rockbox |

## Layout

The loader runs at `IRAM_BASE`. Its first 0x100 bytes are the ARM exception vectors. It contains an EFI firmware volume of 41 images: 40 PE32 and one TE (SecCore). PreEfi and SecCore are linked in place. PreEfi loads DxeMain, which loads the other modules.

## Startup

1. The reset vector reaches a short ARM stub at the end of the loader that enters SecCore (ARM).
2. SecCore enters PreEfi in Thumb state at `InitializePreEfiBootMemory`, which initialises hardware, detects the boot mode and DRAM range and builds the HOB list.
3. `PrepareDramResourcesAndEnterDxe` adds DRAM resource HOBs (`InitializeHobMemoryRange` sets up the list), loads DXE, prepares its stack and enters it through `EnterDxeWithStack`. That stub sets SP, passes the HOB list in r0 and jumps without a return address.
4. DxeMain dispatches drivers (Ata, DxeSst25, SystemConfig, ROM, Aes, IpodFirmwareFS and others) as their protocol dependencies appear, and finally Bds, which loads OSOS.

The DxeSst25 entry function sends EWSR (0x50), then WRSR (0x01) with the value 0, which clears the SST25 block protection, and then installs its protocol. Code that starts this driver and wants to keep the protection must skip the WRSR.

## Boot logo

The DrawLogo module shows the boot logo when DxeMain starts it:

1. It calls the first function of the DrawJpeg protocol with the UTF-16 name `appl`.
2. It calls the first function of the backlight protocol of DxePcf50635 with level 2. That writes 16 to the LEDOUT register (0x28) of the power chip and 1 to LEDENA (0x29). A status bit of the power chip can lower the level to 1.

The protocol GUID of DrawJpeg is the GUID of its module. The backlight protocol is `28b7e144-d74d-46b1-9594-68f5257c77c9`.

DrawJpeg finds the file by its name through FileSystemRead, which takes the first volume that has it. JpegDecoder decodes it into a 320 × 240 buffer with 16 bits per pixel, and DrawJpeg copies that to the display. DrawJpeg then frees both buffers. When the file is missing or cannot be decoded, DrawJpeg shows a built-in 176 × 116 picture that asks to restore the iPod with iTunes.

The updater image `aupd` carries `appl` in the file directory it has for the NOR flash (device `flsh`). It is a 320 × 240 JPEG with the Apple logo. The firmware directory of the 2.0.5 update has no `appl`. BatteryTrap shows `lbat` and `chrg` the same way, with level 1.

## Handoff to OSOS

`Bds_SelectAndBootFirmware` picks an image from the firmware directory by name:
- `diag`, `disk` or `scan` for the special boot modes;
- `aupd` when an update is pending;
- otherwise, with no `dfup` image and an `rsrc` image present, `osr3`, else `osos`.

It starts the image with `Bds_LoadAndStartImage(image, flags, argument)`, flags 0 for OSOS. That function:

1. Reads the 0x800-byte image header into pool memory and verifies it.
2. Allocates pages at the directory entry's load address, then reads and decrypts the body through `DRAM_UNCACHED_ALIAS` (load address OR the alias bit).
3. Writes `BOOT_SYSINFO_MAGIC` and a pointer to `BOOT_DESCRIPTOR + BootDescriptor_sysinfo_magic` and `BootDescriptor_sysinfo`, copies SysInfo to that pointer, and stores the flags at `BootDescriptor_flags`.
4. Sets CPSR to 0xd3 (SVC mode, IRQ and FIQ masked) and branches by register to the load address, so OSOS starts in ARM state with interrupts off.

`Platform_ImportBootSysInfo` reads the same descriptor slot. If the header fails verification and the third argument is 0, a second verifier handles the image.
