# ErgoAstra EAair

[English](README.md) | **简体中文**

> [!IMPORTANT]
> 本项目当前所有文档均由 AI 模型编写，尚未完成人工修改与校对。内容可能存在错误或遗漏，请仔细甄别，并在操作前核实关键信息。后续将逐步完成人工修改与校对。

> **射频性能：尚未验证射频性能是否符合预期。** 暂不对通信距离、时延、吞吐量或可靠性作出承诺。

[贡献者环境搭建](https://github.com/c1od25/ErgoAstra/blob/main/DEVELOPMENT.zh-CN.md) · [ZMK 核心改动](https://github.com/c1od25/zmk/blob/ergoastra/product/ERGOASTRA.zh-CN.md) · [共享模块](https://github.com/c1od25/ErgoAstra-Modules/blob/main/README.zh-CN.md)

EAair 左半区、右半区和无屏接收器都使用 nice!nano v2。半区使用 nRF52840 的片上无线电。

**PCB 设计与外壳三维模型：** EAair 的可编辑源文件目前尚未公开。我们将在各项设计完善后分别公开相应的源文件。

## 源码导读

- [默认键图](boards/shields/ergoastra_v1_ble/ergoastra_v1_ble.keymap)、[矩阵映射](boards/shields/ergoastra_v1_ble/ergoastra_v1_ble-transform.dtsi)和[物理布局](boards/shields/ergoastra_v1_ble/ergoastra_v1_ble-layouts.dtsi)共同定义键位。
- [扩展板设备树](boards/shields/ergoastra_v1_ble)按角色选择硬件。[通用设置](config/common.conf)和[半区设置](config/half.conf)作用范围不同。
- [指示灯模块](config/ergoastra-led)显示电池和蓝牙状态。[无线集成](config/eap4_esb.inc)依赖 ESB 无线控制实现、兼容的 Nordic 组件和本地套件头文件。本仓未附带这些依赖。

## 公开范围与许可

在 x86-64 Linux 或 WSL2 上按[环境指南](https://github.com/c1od25/ErgoAstra/blob/main/DEVELOPMENT.zh-CN.md)准备工具。[清单](config/west.yml)固定了 ZMK 和共享模块版本。在仓库根目录运行：

```sh
./scripts/build.sh --init-key
./scripts/build.sh
```

每套新设备只初始化一次，三端共用同一密钥。请勿公开 `build/images-*/{left,right,dongle}.uf2` 或密钥。构建时会拉取仅用于 Nordic 芯片的 Nordic ESB，并为接收器拉取[固定版本的 EA3 Studio 源码](scripts/ea3.rev)。

原创内容采用 [MIT](LICENSE) 许可。请保留 [ZMK 声明](ZMK-LICENSE)与文件头。

[来源与致谢](https://github.com/c1od25/ErgoAstra/blob/main/CREDITS.zh-CN.md) · [贡献指南](CONTRIBUTING.zh-CN.md) · [安全政策](SECURITY.zh-CN.md)
