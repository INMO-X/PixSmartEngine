#import <UIKit/UIKit.h>

NS_ASSUME_NONNULL_BEGIN

/// 超级夜景（多帧 HDR）。对齐厂商 PixSmartMultiFrameProxy / HDR_SAMPLE_DATA_2：
/// 多帧 JPEG（或同尺寸 NV21）+ params.xml → 合成一张结果图。
///
/// 仅使用 SxsHdrIot + AW_HDR 鉴权与多帧模型，不经过 EIS / 地平线鉴权链路。
@interface PixSmartHdrProcessor : NSObject

/// 直接传入已排好序的 JPEG 路径列表。
/// @param imagePaths 多帧 JPEG 路径（建议按 Input_0 / Input_1 … 顺序）
/// @param paramsXmlPath params.xml 全路径
/// @param sn 眼镜 SN，可传空；须已在有外网时 `prepareWithSerialNumber:`（或此处仍会尝试鉴权）。
+ (nullable UIImage *)processJPEGPaths:(NSArray<NSString *> *)imagePaths
                         paramsXmlPath:(NSString *)paramsXmlPath
                                    sn:(nullable NSString *)sn
                                 error:(NSError * _Nullable * _Nullable)error;

@end

NS_ASSUME_NONNULL_END
