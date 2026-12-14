# PixSmart 算法鉴权说明

适用：视频防抖（EIS）、图片地平线、超级夜景（HDR 多帧）。

鉴权文件、`dvs_config` 模型及其文件名由 **PixSmartEngine SDK 内部资源包**提供。App 只传 SN，不要读取 license / 模型路径。超级夜景使用独立的 `AW_HDR_IOS_License.data` + `SxsHdrIot。``。

## 时机（重要）

手机连眼镜 WiFi AP 做媒体同步时通常**没有外网**。因此：

1. **预鉴权**：BLE 拿到眼镜 SN（0x10）后、连接眼镜热点之前，调用 `PixSmartLicenseAuth.prepare(withSerialNumber:)`（C100 由 `C100PixSmartAuthBootstrap` 自动完成；含 EIS / 地平线 / 超级夜景）。
2. **处理阶段**：`PixSmartStabilizeProcessor` / `PixSmartHorizonProcessor` / `PixSmartHdrProcessor` 仍会走内部鉴权入口；若该 SN 已预鉴权成功则**不再联网**，仅解析 license 路径后继续算法。超级夜景 `PixSmartHdrIotInit` 的 `activationDataPath` 固定传空（与厂商 MultiFrameProxy 一致），激活结果写入 `writablePath`（Application Support/`PixSmartEngine/HDR`），供离线 Init。

## 流程

1. `serialNumber` 可传空字符串或设备 SN；正式链路应传眼镜 SN。
2. 鉴权成功后，只要应用数据不被清理、`identifierForVendor` 没有变更，后续可离线使用 SDK。

## 服务端统计

| 情况 | 计费规则 |
|------|----------|
| 无 SN，只有 `identifierForVendor` | 一个 `identifierForVendor` 计一台 |
| 有 SN | 相同 SN 合并计一台；同一 SN 不超过 10 个不同 `identifierForVendor`（调试机型可特殊处理） |

## 对外接口

| 能力 | App 调用 |
|------|----------|
| 预鉴权（有外网时） | `PixSmartLicenseAuth.prepare(withSerialNumber:)`（EIS + 地平线 + 超级夜景） |
| 视频防抖 EIS | `PixSmartStabilizeProcessor` + `VideoData.serialNumber` |
| 图片地平线 | `PixSmartHorizonProcessor.processImage(..., sn:)` |
| 超级夜景 HDR | `PixSmartHdrProcessor`（`AW_HDR` + 可写激活目录；不改 EIS / 地平线 license） |

## 注意

- 首次鉴权需要联网；真机运行（库无模拟器切片）。
- `PixSmartResources`、`authForType:`、`VideoData` 的 license/bin/config 为 SDK 私有实现。
- `Resources/PixSmartLicenses/*.data` 必须是厂商正式鉴权文件；空占位会导致 `PIXSMART_VS_ERR(-2)`。
