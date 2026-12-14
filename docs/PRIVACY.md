# Privacy（PixSmartEngine）

## 本库清单

`PixSmartEngine/Resources/PrivacyInfo.xcprivacy`，打进 `PixSmartEngine.bundle`，也放进每个 XCFramework 切片。

| Key | 取值 |
|-----|------|
| `NSPrivacyTracking` | `false` |
| `NSPrivacyCollectedDataTypes` | 空。包装层不把视频或 SN 发到自有服务器。联网鉴权发生在厂商库内部。 |
| `NSPrivacyAccessedAPITypes` | File timestamp `C617.1` |

`attributesOfItemAtPath` 用来读授权文件大小（小于 32 字节视为无效）。文件在 App 包内的资源 bundle 里。不用时间戳本身。

不读 UserDefaults、开机时间、磁盘空间。

## 厂商库

四个动态 framework 都没有隐私清单，嵌入后由宿主重新签名。鉴权是否上传 SN 由厂商实现，本清单不代它声明原因码。需要外网的时机见 `docs/AUTH.md`。

宿主声明相册或文件访问权限。序列号由 App 传入。
