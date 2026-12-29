# Disk hardware

`power.md` describes disk power and the two drivers. This page describes what the drivers ask of a drive.

## Limits

| Item | Value |
|---|---|
| Sector size | 512 bytes. IDENTIFY word 106 is not read. From the code, a drive with 4096-byte logical sectors does not work |
| Block size above the driver | 4096 bytes (`Disk_GetBlockBytes`). MBR start and size fields use this unit |
| ATA without LBA48 | a transfer with lba + count above 0x10000000 returns `DiskError_PastLba28`. The last usable sector is 0x0fffffff (128 GiB) |
| With LBA48 | 32-bit sector numbers, 2 TiB. A larger drive reports the low 32 bits of its size |
| Sectors for each command | ATA with DMA or without LBA48: up to 256. ATA by PIO with LBA48: up to 65536. CE-ATA: the whole request, up to 2048 |

`DiskPort_Init` reads the capacity once at start with `Disk_GetBlockCount`.

## Start of an ATA drive

`ATA_Open` runs at every power-up:

1. Power on, PIO mode 0 timing, up to 10 s for the drive to become ready.
2. IDENTIFY (`ATA_IdentifyDrive`).
3. SMART on, when the drive has it switched off.
4. The best DMA mode, up to Ultra DMA 4 (`ATA_SelectTransferMode`). There is no cable check.
5. Write cache on and read-ahead on. Errors are ignored.

A drive without DMA works by PIO. Single sectors and buffers that are not 4-byte aligned also go by PIO. A drive that sets IDENTIFY word 53 bit 2 but reports no Ultra DMA mode gets DMA without a set mode.

## Commands that are not used

The drivers set no standby timer and send no power management, SMART data or temperature command. The disk spins down when the last client releases it (`DiskHoldTask_Run`). `DiskMedia_ExecuteCommand` answers IDENTIFY, SMART and SET FEATURES requests with success and sends nothing.

## Errors

An ATA command or DMA run has up to 5 s for its interrupt and 5 s more until the drive is ready. The drivers do not retry and do not reset the drive. `DiskDevice_ReadSectors` reads up to 8 blocks a second time after an error. `DiskMedia_ReadBlocks` reports every driver error except `DiskError_InterruptTimeout` as an uncorrectable error.

The layer above the drivers resets the drive with `Disk_ResetDrive` when a request completes as a timeout. The read and write methods of both drivers do not return `DiskError_InterruptTimeout`.

## Weak battery

`Disk_SetPower` needs external power that `Disk_HasExternalPower` accepts, or 3400 mV (`Disk_CheckBatteryVoltage`). It needs this to switch the disk off too. The limit is 3600 mV while an external supply is present but not accepted, or while `PMU_IsBatteryLow` answers 1. Below the limit it wakes `LowBatteryTask_Run` and waits. The task turns the iPod off after a 10000-tick timer, and connecting power stops the timer. The rule is the same for a flash adapter. TODO: observe the task on an iPod.

## Partitions

The firmware partition has MBR type 0 or 0x3f, or the name Apple_MDFW in an Apple partition map. The data partition has to start in the block after it. `Partition_FindData` reads that block and accepts one of these:

- a second MBR with an entry of type 1, 4, 6, 0xb, 0xc or 0xe
- an Apple partition map with Apple_HFS
- a boot sector with "FAT" at byte 0x34 or 0x2b

A FAT32 boot sector without that text does not mount.

At every start the first power-up of disk unit 1 looks for the firmware partition in block 0. When the table has none, when an MBR gives its entry a size of 0, or when the block cannot be read, `Partition_WriteFirmwareLayout` overwrites the partition table and the first block of the data area. Keep a firmware entry with its real start and size in the table of a new disk. The emulator confirmed it for a table without a firmware entry and for an entry of size 0. The start wrote blocks 0, 63, 16447 and 16510, and the new table has no entry for the old data partition.
