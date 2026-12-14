#import "VideoData.h"

NS_ASSUME_NONNULL_BEGIN

/// SDK 内部字段：鉴权文件 / 模型目录 / config 名由 PixSmartResources 填充，不对外暴露。
@interface VideoData ()
@property (nonatomic, copy, nullable) NSString *binPath;
@property (nonatomic, copy, nullable) NSString *configBinName;
@property (nonatomic, copy, nullable) NSString *licensesFilePath;
/// 从 PixSmartEngine.bundle 填充防抖鉴权与模型路径；缺失返回 NO。
- (BOOL)applyBundledStabilizeResources;
@end

NS_ASSUME_NONNULL_END
