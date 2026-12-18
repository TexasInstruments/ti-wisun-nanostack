# TI Wi-SUN Nanostack

TI's Wi-SUN nanostack source distribution, including networking protocols, public interfaces and supporting frameworks.

## Contents

- `nanostack/`: core stack, public interfaces, eventloop, mesh API, CoAP service and HAL/target material.
- `frameworks/`: libservice, random library, trace, CoAP, auxiliary frameworks and vendor tests.
- `mbedtls/`: mbed TLS 2.22.0 cryptographic sources, headers and platform material.
- `source/ti/`: the TI SDK files (SDK-relative paths) that the Linux host (`lprf-dallas-wisun-wfantund`) builds from, outside the three trees above: the NCP/Spinel interface, the RCP host code, NV storage, `application.h`, and a few MAC headers. See "SDK sources" below.
- `PROVENANCE.md`: snapshot metadata and integration boundaries.
- `docs/SDK_CHANGES.md`: structured log of every change to the SDK files in `source/ti/` (per file and line range, interface added, how to verify). `docs/sdk_changes.json` is its machine-readable twin and `docs/check_sdk_changes.py` checks the tree against it.
- `LICENSES.md`: component license and notice index.
- `VENDOR_MANIFEST.json`: vendor paths, Git blob IDs, file modes, SHA-256 hashes and byte sizes.

## Integration

Use this repository as a pinned source dependency. Its root contains `frameworks/` and `nanostack/`; consumers may mount it at `source/third_party/mbed/` to retain that directory layout.

Select the source files and headers required by your product. Consumers provide build manifests, toolchains, include ordering, board and role configuration, operating-system ports, MAC/radio integration, crypto adapters and packaging.

The sources contain TI-specific profiles and guarded dependencies on external nonvolatile-storage, MAC and host interfaces. Supply the adapters required by the selected configuration. This repository does not provide a standalone firmware build.

Consumers select mbedTLS features and provide their own crypto configuration and hardware adapters. Product-specific source changes to `nanostack/`, `frameworks/` and `mbedtls/` belong in reviewed consumer patches, not in this common baseline. The `source/ti/` files are edited in place (see "SDK sources"). Bootloader utilities are outside this distribution.

## SDK sources (`source/ti/`)

`source/ti/` holds 110 files at the same relative paths as in TI SimpleLink SDK 8.33.00.14 (`source/ti/...`). Together with `nanostack/`, `frameworks/` and `mbedtls/`, mounted as `source/third_party/mbed/nanostack`, `source/third_party/mbed/frameworks` and `source/third_party/ti_wisunfan/mbedtls`, they form the SDK tree the Linux host builds from, so no TI SDK install is needed.

104 of them are byte-identical to SDK 8.33.00.14. These are **modified**, to add SUN OFDM (option 1 MCS 3 to 6, option 2 MCS 4 and 6) and the run-time PHY properties (profile name, OFDM option, OFDM MCS):

- `ti/ti_wisunfan/rcp/rcp_types.h`, `rcp/rcp_host_helpers.c`
- `ti/ti_wisunfan/ncp_interface/src/lib/spinel/spinel.h`
- `ti/ti_wisunfan/ncp_interface/src/ncp/ncp_base_mtd.cpp`, `ncp/ncp_base_dispatcher.cpp`

and this is **new**: `ti/ti_wisunfan/apps/common/include/phy_profile.h`. Details, line ranges and the interface added: [`docs/SDK_CHANGES.md`](docs/SDK_CHANGES.md).

The files are a subset: the host's compile-time inputs, not the whole SDK. They are not covered by `VENDOR_MANIFEST.json`, which describes only the original nanostack and mbedtls snapshot.

## Changes and releases

Pin an exact reviewed commit. Do not follow a moving branch during normal builds. Validate dependency updates in each consuming product before release.

Preserve component licenses, notices and copyright headers. Keep builds and generated outputs outside the source checkout.
