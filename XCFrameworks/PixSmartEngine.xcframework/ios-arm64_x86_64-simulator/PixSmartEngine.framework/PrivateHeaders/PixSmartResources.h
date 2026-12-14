#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

/// SDK 内部资源定位（私有头）。鉴权文件与 dvs_config 模型不对外暴露路径/文件名。
@interface PixSmartResources : NSObject
+ (nullable NSString *)modelsDirectory;
+ (nullable NSString *)stabilizationLicensePath;
+ (nullable NSString *)horizonLicensePath;
/// 超级夜景（HDR）鉴权文件路径；不影响 EIS / 地平线定位逻辑。
+ (nullable NSString *)hdrLicensePath;
/// 超级夜景鉴权/缓存可写目录（Application Support）；Init 会把激活结果写到这里，供离线复用。
+ (nullable NSString *)hdrWritableDirectory;
+ (NSString *)defaultStabilizeConfigBinName;
@end

NS_ASSUME_NONNULL_END
