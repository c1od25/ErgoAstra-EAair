# ErgoAstra EAair

**English** | [简体中文](README.zh-CN.md)

> [!IMPORTANT]
> AI models wrote all current project documentation. Human editing and proofreading are still pending. The documentation may contain errors or omissions. Read it critically and verify key details before taking action. Human editors will revise and proofread the documents in stages.

> **RF performance:** It has not been verified that radio performance meets the intended requirements. No claims are made about range, latency, throughput or reliability.

[Contributor setup](https://github.com/c1od25/ErgoAstra/blob/main/DEVELOPMENT.md) · [ZMK changes](https://github.com/c1od25/zmk/blob/ergoastra/product/ERGOASTRA.md) · [Shared modules](https://github.com/c1od25/ErgoAstra-Modules)

EAair uses nice!nano v2 for the left half, right half and headless receiver. The halves use the nRF52840 onboard radio.

**PCB designs and 3D enclosure models:** The editable source files for EAair are not yet public. We will publish the files for each design once it is complete.

## Source map

- [Default keymap](boards/shields/ergoastra_v1_ble/ergoastra_v1_ble.keymap), [matrix transform](boards/shields/ergoastra_v1_ble/ergoastra_v1_ble-transform.dtsi) and [physical layout](boards/shields/ergoastra_v1_ble/ergoastra_v1_ble-layouts.dtsi) define key positions.
- [Shield overlays](boards/shields/ergoastra_v1_ble) select hardware by role. [Common settings](config/common.conf) and [half settings](config/half.conf) have different scopes.
- [Indicator module](config/ergoastra-led) handles battery and Bluetooth status. [Radio integration](config/eap4_esb.inc) needs the ESB owner, compatible Nordic components and a local kit header. Those dependencies are not bundled.

## Scope and licensing

On x86-64 Linux or WSL2, follow [setup](https://github.com/c1od25/ErgoAstra/blob/main/DEVELOPMENT.md) for prerequisites. [The manifest](config/west.yml) pins ZMK and shared modules. Run from the repository root:

```sh
./scripts/build.sh --init-key
./scripts/build.sh
```

Initialize once per new kit. Reuse its key for all three roles. Keep `build/images-*/{left,right,dongle}.uf2` and the key private. The build fetches Nordic ESB for Nordic ICs and [pinned EA3 Studio sources](scripts/ea3.rev) for the receiver.

Original work uses [MIT](LICENSE). Retain the [ZMK notice](ZMK-LICENSE) and file headers.

[Credits](https://github.com/c1od25/ErgoAstra/blob/main/CREDITS.md) · [Contributing](CONTRIBUTING.md) · [Security](SECURITY.md)
