#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

/// PixSmart 联网鉴权对外入口。鉴权文件路径由 SDK 内部解析，App 只传 SN。
///
/// 须在**手机仍可访问外网**时调用（拿到眼镜 SN 之后、连接眼镜 WiFi AP 之前）。
/// 成功后同 SN 后续处理可离线（含连眼镜热点时的同步入库）。
@interface PixSmartLicenseAuth : NSObject

/// 预鉴权视频防抖 + 图片地平线 + 超级夜景。可重复调用；同一 SN 成功后会跳过重复联网。
+ (void)prepareWithSerialNumber:(nullable NSString *)serialNumber;

/// 资源包里缺少的授权 / 模型文件名。空数组表示 `PixSmartEngine.bundle` 里文件齐全。
+ (NSArray<NSString *> *)missingResourceFileNames;

@end

NS_ASSUME_NONNULL_END
