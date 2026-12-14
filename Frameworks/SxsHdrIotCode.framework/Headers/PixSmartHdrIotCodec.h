//
//  HdrIotCodec.h
//  HdrIotCodec
//
//  Created by PixSmart on 2025/6/23.
//

#ifndef PIXSMART_HDR_IOT_CODEC_H
#define PIXSMART_HDR_IOT_CODEC_H

#ifdef __cplusplus
extern "C" {
#endif

#define SXS_HDR_API __attribute__((visibility ("default")))

SXS_HDR_API int PixSmartHdrCodecDecompressHeader(unsigned char *jpegBuffer, unsigned long jpegBufferSize, int *width, int *height);
SXS_HDR_API int PixSmartHdrCodecDecompressToI420(unsigned char *jpegBuffer, unsigned long jpegBufferSize, unsigned char *yuvBuffer, int *width, int *height);
SXS_HDR_API int PixSmartHdrIotCompressToJpeg(unsigned char *i420, int width, int height, int quality, unsigned char **jpegBuffer, unsigned long *jpegBufferSize);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif //PIXSMART_HDR_IOT_CODEC_H
