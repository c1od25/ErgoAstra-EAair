# ErgoAstra EAair

**English** | [简体中文](README.zh-CN.md) · [Third-party licenses](https://github.com/c1od25/ErgoAstra/blob/main/doc/THIRD_PARTY_LICENSES.md)

> [!IMPORTANT]
> This project’s documentation was written with AI assistance. Human editing and proofreading are still pending. The documentation may contain errors or omissions. Read it critically and verify key details before taking action. Human editors will revise and proofread the documents in stages.

Check EAair build pins, roles and ESB settings. Run `./scripts/test.sh` at the repository root without hardware.

[Host tests](https://github.com/c1od25/ErgoAstra/blob/main/doc/TESTING.md) · [Architecture and dependencies](https://github.com/c1od25/ErgoAstra/blob/main/doc/ARCHITECTURE.md) · [AI-assisted development](https://github.com/c1od25/ErgoAstra/blob/main/doc/AI_DEVELOPMENT.md)

> **RF performance:** It has not been verified that radio performance meets the intended requirements. No claims are made about range, latency, throughput or reliability.

[Contributor setup](https://github.com/c1od25/ErgoAstra/blob/main/doc/DEVELOPMENT.md) · [ZMK changes](https://github.com/c1od25/zmk/blob/ergoastra/product/ERGOASTRA.md) · [Shared modules](https://github.com/c1od25/ErgoAstra-Modules)

## Hardware

EAair uses a nice!nano v2 (nRF52840) in each half and in the receiver, which has no display. Both halves support USB, Bluetooth LE and a dedicated 2.4 GHz link.

In 2.4 GHz mode, all three devices exchange EAP4 frames over the nRF52840 on-chip radio using the [Nordic ESB backend](https://github.com/c1od25/ErgoAstra-Modules/tree/main/modules/esb). The receiver combines input from both halves and sends USB HID reports to the host.

PCB design files and 3D enclosure models will be published as each design is finalized.

## Keymap and board configuration

- [Default keymap](boards/shields/ergoastra_v1_ble/ergoastra_v1_ble.keymap), [matrix transform](boards/shields/ergoastra_v1_ble/ergoastra_v1_ble-transform.dtsi) and [physical layout](boards/shields/ergoastra_v1_ble/ergoastra_v1_ble-layouts.dtsi) define key positions.
- [Shield overlays](boards/shields/ergoastra_v1_ble) define the hardware connections for each role. All three devices load [common.conf](config/common.conf). Both halves also load [half.conf](config/half.conf).
- The [indicator module](config/ergoastra-led) displays battery and Bluetooth status. The [radio configuration](config/eap4_esb.inc) integrates EAP4 with Nordic ESB.

## Firmware build

On x86-64 Linux or WSL2, follow [setup](https://github.com/c1od25/ErgoAstra/blob/main/doc/DEVELOPMENT.md) for prerequisites. [The manifest](config/west.yml) pins ZMK and shared modules. Run from the repository root:

```sh
./scripts/build.sh --init-key
./scripts/build.sh
```

Use `--init-key` once per new kit. For subsequent builds, run `./scripts/build.sh` alone. Both halves and the receiver share one key. Keep the key and `build/images-*/{left,right,dongle}.uf2` private.

The build script downloads Nordic ESB and a [pinned revision](scripts/ea3.rev) of the EA3 Studio sources for the receiver.

## Licensing and attribution

Nordic ESB is restricted to Nordic ICs under the [Nordic license](https://github.com/c1od25/ErgoAstra-Modules/blob/main/modules/esb/patches/NORDIC-LICENSE).

Original work uses [MIT](LICENSE). Retain the [ZMK notice](ZMK-LICENSE) and file headers.

[Credits](https://github.com/c1od25/ErgoAstra/blob/main/doc/CREDITS.md) · [Contributing](CONTRIBUTING.md) · [Security](SECURITY.md)
