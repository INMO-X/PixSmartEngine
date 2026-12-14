#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@interface VideoData : NSObject <NSSecureCoding>

#pragma mark - Static Constants（业务 sidecar / 样例目录约定）
@property (class, nonatomic, readonly) NSString *VIDEO_DATA;
@property (class, nonatomic, readonly) NSString *DATA_VIDEO_FILE;
@property (class, nonatomic, readonly) NSString *DATA_ACCEL_FILE;
@property (class, nonatomic, readonly) NSString *DATA_GYRO_FILE;
@property (class, nonatomic, readonly) NSString *DATA_INFO_FILE;
@property (class, nonatomic, readonly) NSString *DESCRIBE_FILE;
@property (class, nonatomic, readonly) NSString *SRC_VIDEO_FILE;
@property (class, nonatomic, readonly) NSString *EIS_VIDEO_FILE;

#pragma mark - Class Methods
+ (BOOL)isEisDataDirectory:(NSURL *)directory;
+ (BOOL)isVideoData:(NSURL *)directory;
+ (VideoData *)dataFromFolderPath:(NSString *)folderPath;
+ (VideoData *)dataFromVideoFolderPath:(NSString *)folderPath;

#pragma mark - Instance Properties
/// IMU / 逐帧数据所在目录（含 data_video.txt、data_gyro.txt 等）。
@property (nonatomic, copy) NSString *dataPath;
@property (nonatomic, copy) NSString *srcVideoPath;
@property (nonatomic, copy) NSString *dstVideoPath;
@property (nonatomic, copy) NSString *describe;
@property (nonatomic, copy) NSString *activationCodeFilePath;
/// 设备 SN，可空；鉴权统计用。鉴权文件与模型由 SDK 内部资源包提供。
@property (nonatomic, copy) NSString *serialNumber;
/// 超像素 EIS 输出宽高（像素），来自合并 TXT 的 `[RESOLUTION]`。
/// 均为 0 时输出与源视频轨 naturalSize 相同。
@property (nonatomic, assign) NSInteger outputWidth;
@property (nonatomic, assign) NSInteger outputHeight;

@end

NS_ASSUME_NONNULL_END
