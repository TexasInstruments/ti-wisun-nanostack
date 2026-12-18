# Distribution provenance

## Initial snapshot

This repository contains a TI-modified nanostack development snapshot. It does not identify a pristine upstream Arm release.

| Item | Value |
| --- | --- |
| Snapshot identifier | `6410d4c4b7a69a39291a6aeab829c64bc12a5c90` |
| Snapshot date | 2026-11-03 |
| Vendor file count | 964 |
| Vendor content bytes | 10,249,775 |
| Import method | Preserve tracked file contents and executable modes |

`VENDOR_MANIFEST.json` records the imported vendor paths, Git blob IDs, modes, SHA-256 hashes and byte sizes. Root documentation, the manifest and the root `.gitignore` are repository additions. Vendor documentation, Makefiles, license files and notices retain their original contents.

## Cryptographic component

The `mbedtls/` component preserves 292 tracked files from the same snapshot identifier, including mbed TLS 2.22.0 headers, sources, platform material, licenses and importer metadata. Its baseline AES source does not contain consumer-specific encrypt-only guards. Consumers retain their crypto configuration, hardware adapters and optional patches.

The manifest includes both the original 964-file stack snapshot and this cryptographic component. The distribution excludes bootloader utilities, product portability layers, build outputs and local environment files.

## Integration boundaries

Consumers supply platform adapters and product configuration. The distribution contains TI-specific profiles and guarded integration points for nonvolatile storage, MAC and host interfaces.

Consumers may select public/internal headers, stack implementations or supporting framework sources according to their configuration. Source selection and dependency validation belong to the consuming build; the snapshot is not a standalone firmware image.

Consumer integration requires build, packaging and hardware validation appropriate to the product.

## SDK sources (`source/ti/`)

| Item | Value |
| --- | --- |
| Origin | TI SimpleLink CC13xx/CC26xx SDK 8.33.00.14, `source/ti/` (same relative paths) |
| File count | 110 (109 from the SDK plus 1 new file) |
| Identical to the SDK | 104, verified byte for byte |
| Modified | 5: `rcp/rcp_types.h`, `rcp/rcp_host_helpers.c`, `ncp_interface/src/lib/spinel/spinel.h`, `ncp_interface/src/ncp/ncp_base_mtd.cpp`, `ncp_interface/src/ncp/ncp_base_dispatcher.cpp` |
| New | `apps/common/include/phy_profile.h` |
| Selection | Every `source/ti/` file the Linux host build (border router and router node) compiles or includes, taken from the compiler's own dependency list |

The five modified files are byte-equal to `lprf-dallas-wisunfan` branch `wisun-next` before the change (checked). The change adds SUN OFDM to the RCP host code (option 1 MCS 3 to 6 and option 2 MCS 4 and 6) and three run-time Spinel properties: PHY profile name (0x3D10), OFDM option (0x3D11) and OFDM MCS (0x3D12). These files are not listed in `VENDOR_MANIFEST.json`.

