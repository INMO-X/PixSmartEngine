#import <UIKit/UIKit.h>

NS_ASSUME_NONNULL_BEGIN

/// 图片地平线校正。对齐厂商 PixSmartVsPoseProxy / ImageIOTProxy：开启地平线、不自动旋转；
/// 产品侧关闭裁剪以保留完整画幅（厂商 sample 默认开启 3:4 裁剪）。
@interface PixSmartHorizonProcessor : NSObject

/// @param sn 眼镜 SN，可传空；须已在有外网时 `prepareWithSerialNumber:`（或此处仍会尝试鉴权）。
+ (nullable UIImage *)processImage:(UIImage *)image
                            accelX:(float)accelX
                            accelY:(float)accelY
                            accelZ:(float)accelZ
                                sn:(nullable NSString *)sn
                             error:(NSError * _Nullable * _Nullable)error;

@end

NS_ASSUME_NONNULL_END
