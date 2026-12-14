#ifndef PIXSMART_VS_POSE_IMAGEPROCESSOR_H
#define PIXSMART_VS_POSE_IMAGEPROCESSOR_H

#include "pixsmart_comdef.h"

#ifdef __cplusplus
extern "C" {
#endif

#define PIXSMART_VS_POSE_IMAGEPROCESSOR_API __attribute__((visibility ("default")))

typedef enum {
    YUV_FORMAT_I420 = 0,
    YUV_FORMAT_NV21 = 1,
} PIXSMART_IMAGEPROCESSOR_VS_POSE_FRAME_YUV_FORMAT;

typedef struct {
    void * mDataY;
    void * mDataUv;
    void * mDataYuv;
} PIXSMART_IMAGEPROCESSOR_VS_POSE_FRAME_YUV_DATA;

typedef struct {
    int mY;
    int mUv;
} PIXSMART_IMAGEPROCESSOR_VS_POSE_FRAME_YUV_DATA_STRIDE;

typedef struct _tag_PIXSMART_IMAGEPROCESSOR_VS_POSE_FRAME_YUV
{
    MInt32                                                i32Width;
    MInt32                                                i32Height;
    PIXSMART_IMAGEPROCESSOR_VS_POSE_FRAME_YUV_FORMAT      format;
    PIXSMART_IMAGEPROCESSOR_VS_POSE_FRAME_YUV_DATA        data;
    PIXSMART_IMAGEPROCESSOR_VS_POSE_FRAME_YUV_DATA_STRIDE stride;
} PIXSMART_IMAGEPROCESSOR_VS_POSE_FRAME_YUV, *LPPIXSMART_IMAGEPROCESSOR_VS_POSE_FRAME_YUV;

// check vs license
PIXSMART_VS_POSE_IMAGEPROCESSOR_API void PixSmartVsPoseImageProcessorInit(
        MHandle                                         *pHandle,
        MPCChar                                         licensePath,
        MPCChar                                         sn_data,
        MPCChar                                         activation_data_path);

PIXSMART_VS_POSE_IMAGEPROCESSOR_API int PixSmartVsPoseImageProcessorProcess(
        MHandle                                         *pHandle,
        LPPIXSMART_IMAGEPROCESSOR_VS_POSE_FRAME_YUV     srcImage,
        LPPIXSMART_IMAGEPROCESSOR_VS_POSE_FRAME_YUV     dstImage,
        MRECT                                           cropRect,
        MFloat                                          *accData,
        MInt32                                          cameraDirection,
        MInt32                                          autoRotate,
        MInt32                                          enableHorizon
);

PIXSMART_VS_POSE_IMAGEPROCESSOR_API void PixSmartVsPoseImageProcessorSetLogEnable(
        MHandle                                         *pHandle,
        MInt32                                          enable);

PIXSMART_VS_POSE_IMAGEPROCESSOR_API void PixSmartVsPoseImageProcessorUninit(
        MHandle                                         *pHandle);


#ifdef __cplusplus
} /* extern "C" */
#endif

#endif //PIXSMART_VS_IMAGEPROCESSOR_H
