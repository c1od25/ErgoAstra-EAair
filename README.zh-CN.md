# ErgoAstra EAair

[English](README.md) | **简体中文** · [第三方许可清单](https://github.com/c1od25/ErgoAstra/blob/main/doc/THIRD_PARTY_LICENSES.zh-CN.md)

> [!IMPORTANT]
> 本项目文档在 AI 模型的辅助下编写，尚未完成人工修改与校对。内容可能存在错误或遗漏，请仔细甄别，并在操作前核实关键信息。后续将逐步完成人工修改与校对。

> **射频性能：尚未验证射频性能是否符合预期。** 暂不对通信距离、时延、吞吐量或可靠性作出承诺。

[贡献者环境搭建](https://github.com/c1od25/ErgoAstra/blob/main/doc/DEVELOPMENT.zh-CN.md) · [ZMK 核心改动](https://github.com/c1od25/zmk/blob/ergoastra/product/ERGOASTRA.zh-CN.md) · [共享模块](https://github.com/c1od25/ErgoAstra-Modules/blob/main/README.zh-CN.md)

## 硬件配置

EAair 的左右半区和无屏 2.4 GHz USB 接收器（Dongle）均采用 nice!nano v2（nRF52840）。左右半区支持 USB、低功耗蓝牙和 2.4 GHz 三种连接模式。

三端均通过[Nordic ESB 后端](https://github.com/c1od25/ErgoAstra-Modules/tree/main/modules/esb)使用 nRF52840 片上射频。

虚线表示 BLE 也使用这套射频硬件。只有 ESB 路径向接收器发送 EAP4 帧。

```mermaid
flowchart LR
    subgraph half["每个半区 · nRF52840"]
        BLE["BLE"] -.-> Radio["片上 RADIO"]
        ESB["Nordic ESB"] -->|MPSL 时隙| Radio
    end
    Radio -->|ESB 承载 EAP4| D["接收器 · nRF52840"]
    D -->|USB HID| H["主机"]
```

**2.4 GHz 输入路径：** 左右半区 → Nordic ESB 承载 EAP4 → nRF52840 接收器 → USB HID 主机。

每个半区的 BLE 与 ESB 共用片上射频。[半区配置](config/half.conf)启用 MPSL 时隙，供 ESB 访问射频硬件。

PCB 设计文件和外壳三维模型将在各自设计定稿后公开。

## 键位布局与板级配置

- [默认键图](boards/shields/ergoastra_v1_ble/ergoastra_v1_ble.keymap)、[矩阵映射](boards/shields/ergoastra_v1_ble/ergoastra_v1_ble-transform.dtsi)和[物理布局](boards/shields/ergoastra_v1_ble/ergoastra_v1_ble-layouts.dtsi)共同定义键位。
- [设备树覆盖文件](boards/shields/ergoastra_v1_ble)分别定义左右半区和接收器的硬件连接。三端共用 [common.conf](config/common.conf)，两侧半区另加载 [half.conf](config/half.conf)。
- [指示灯模块](config/ergoastra-led)显示电池和蓝牙状态。[无线配置](config/eap4_esb.inc)负责集成 EAP4 与 Nordic ESB。

## 固件构建

在 x86-64 Linux 或 WSL2 上按[环境指南](https://github.com/c1od25/ErgoAstra/blob/main/doc/DEVELOPMENT.zh-CN.md)准备工具。[清单](config/west.yml)固定了 ZMK 和共享模块版本。在仓库根目录运行：

```sh
./scripts/build.sh --init-key
./scripts/build.sh
```

仅在首次为新套件生成密钥时运行 `--init-key`。后续构建直接运行 `./scripts/build.sh`。左右半区和接收器共用同一密钥。请勿公开密钥或 `build/images-*/{left,right,dongle}.uf2`。

构建脚本下载 Nordic ESB，并按[指定版本](scripts/ea3.rev)获取接收器所需的 EA3 Studio 源码。

检查 EAair 构建版本、角色与 ESB 配置。在仓库根目录运行 `./scripts/test.sh`，无需硬件。

## 许可与署名

Nordic ESB 仅限用于 Nordic 芯片，详见 [Nordic 许可条款](https://github.com/c1od25/ErgoAstra-Modules/blob/main/modules/esb/patches/NORDIC-LICENSE)。

原创内容采用 [MIT](LICENSE) 许可。请保留 [ZMK 声明](ZMK-LICENSE)与文件头。

[来源与致谢](https://github.com/c1od25/ErgoAstra/blob/main/doc/CREDITS.zh-CN.md) · [贡献指南](CONTRIBUTING.zh-CN.md) · [安全政策](SECURITY.zh-CN.md)
