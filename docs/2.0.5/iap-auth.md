# iAP accessory authentication

Authentication-gated iAP lingos require an Apple authentication coprocessor in the accessory. The iPod requests the accessory certificate and a signature over a nonce, verifies the signature and, on success, marks the accessory authenticated.

## Handshake

The General Lingo (`0x00`) carries the exchange over the dock serial or USB transport:

| iPod request | Accessory response | Purpose |
|---|---|---|
| `GetDevAuthenticationInfo` (`0x14`) | `RetDevAuthenticationInfo` (`0x15`) | Supply the accessory certificate |
| `GetDevAuthenticationSignature` (`0x17`) | `RetDevAuthenticationSignature` (`0x18`) | Supply the signature over the challenge |

The iPod reports the result with `AckDevAuthenticationStatus` (`0x19`).

## Verification gate

`IAP_HandleDeviceAuthenticationSignature` handles `RetDevAuthenticationSignature` (0x18). It reads the accessory id from the packet with `IAP_GetPacketAccessoryId`, takes that accessory's record in `IAP_AuthRecords` at stride `IAPAuthRecord_bytes`, picks a verifier by `IAPAuthRecord_verifier_kind` and answers with `AckDevAuthenticationStatus` (0x19):

| Kind | Verifier |
|---|---|
| 1 | `IAP_VerifyDeviceSignatureRSA` |
| 2 | `IAP_VerifyDeviceSignatureAlternate` |

Both verifiers return 0 on success. On 0 the handler calls `IAP_SetAccessoryAuthState` with state 6, authenticated. That state is held at `IAPAuthRecord_auth_state` and unlocks the gated lingos. Any other result refuses them.

Each verifier has one caller, a `BL` in `IAP_HandleDeviceAuthenticationSignature`, at `IAP_VerifyDeviceSignatureRSA_call` and `IAP_VerifyDeviceSignatureAlternate_call`. Replacing both calls with handlers that return 0 bypasses signature verification. The accessory still has to answer the certificate and signature requests.

The RSA verifier takes `(manager, channel, key_id, signature, signature_bytes)`, the byte count on the stack. The alternate verifier takes `(authentication, signature, signature_bytes)`, all in registers. Both return status in r0.

Call-site hooks leave the verifier entries intact and restore the original calls when unbound, so unlike entry patches they need no proof that the accessory task is outside both verifiers during core boot. Restoring verification applies to later handshakes and does not revoke an existing authenticated state.
