/*----------------------------------------------------------------------------------------------
*
* This file is PixSmart's property. It contains PixSmart's trade secret, proprietary and
* confidential information.
*
* The information and code contained in this file is only for authorized PixSmart employees
* to design, create, modify, or review.
*
* DO NOT DISTRIBUTE, DO NOT DUPLICATE OR TRANSMIT IN ANY FORM WITHOUT PROPER AUTHORIZATION.
*
* If you are not an intended recipient of this file, you must not copy, distribute, modify,
* or take any action in reliance on it.
*
* If you have received this file in error, please immediately notify PixSmart and
* permanently delete the original and any copy of any file and any printout thereof.
*
*-------------------------------------------------------------------------------------------------*/

#ifndef PIXSMART_HDR_IOT_H
#define PIXSMART_HDR_IOT_H

#ifdef __cplusplus
extern "C" {
#endif

#include "PixSmartHdrTypeDef.h"

#define PIXSMART_HDR_IOT_VER "PIXSMART_HDR_IOT_2.0.4.503349"

/**
 * @brief init
 *
 * @param[in,out]   pHandle             Pointer to the HDR object
 * @param[in]       licensePathname     License file name, is not a directory, eg: "/vendor/etc/sxs_hdr/AW_HDR_License.data"
 * @param[in]       snString            SN string
 * @param[in]       activationDataPath  Activation data path
 * @param[in]       binPath             Bin file directory, eg: "/vendor/etc/sxs_hdr"
 * @param[in]       writablePath        Writable directory, better performance if has writable directory, eg: "/data/vendor/sxs_hdr"
 * @return                              refer to the PixSmartHdrStatus
 */
SXS_HDR_API int PixSmartHdrIotInit(PixSmartHdrHandle *pHandle, const char *licensePathname, const char *snString, const char *activationDataPath, const char *binPath, const char *writablePath);

/**
 * @brief call the api if the resolution is changed
 *
 * @param[in]       pHandle        Pointer to the HDR object
 * @param[in]       param          refer to PixSmartHdrInitParam
 * @return                         refer to the PixSmartHdrStatus
 */
SXS_HDR_API int PixSmartHdrIotSetParameter(PixSmartHdrHandle *pHandle, PixSmartHdrInitParam *param);

/**
 * @brief set dump directory
 *
 * @param[in]       pHandle        Pointer to the HDR object
 * @param[in]       dumpPath       dump directory
 * @param[in]       enabled        flag of dump
 * @return                         refer to the PixSmartHdrStatus
 */
SXS_HDR_API int PixSmartHdrIotSetDumpDirectory(PixSmartHdrHandle *pHandle, const char *dumpPath, bool enabled);

/**
 * @brief load xml
 *
 * @param[in]       pHandle        Pointer to the HDR object
 * @param[in]       paramXml       param xml
 * @return                         refer to the PixSmartHdrStatus
 */
SXS_HDR_API int PixSmartHdrIotLoadXml(PixSmartHdrHandle *pHandle, const char *paramXml);

/**
 * @brief add different exposure image
 *
 * @param[in]       pHandle         Pointer to the HDR object
 * @param[in]       image           input nv21 image, refer to the PixSmartHdrImage
 * @param[in]       ev              exposure compensation
 * @param[in]       exposureTimeUs  exposure time[Us]
 * @param[in]       sensitivity     iso
 * @param[in]       isBaseImage     is base image or not
 * @return                          refer to the PixSmartHdrStatus
 */
SXS_HDR_API int PixSmartHdrIotAddImage(PixSmartHdrHandle *pHandle, PixSmartHdrImage *image, int ev, int exposureTimeUs, int sensitivity, bool isBaseImage);

/**
 * @brief merge three different exposure image
 *
 * @param[in]       pHandle     Pointer to the HDR object
 * @param[out]      result      output nv21 image, refer to the PixSmartHdrImage
 * @return                      refer to the PixSmartHdrStatus
 */
SXS_HDR_API int PixSmartHdrIotProcess(PixSmartHdrHandle *pHandle, PixSmartHdrImage *result);

/**
 * @brief i420 to nv21
 *
 * @param[in]       pHandle                   Pointer to the HDR object
 * @param[in,out]   yuv                            input i420 image, output nv21 image
 * @param[in]       width                        input image width
 * @param[in]       height                      input image height
 * @return                          refer to the PixSmartHdrStatus
 */
SXS_HDR_API int PixSmartHdrIotI420ToNv21(PixSmartHdrHandle *pHandle, unsigned char *yuv, int width, int height);

/**
 * @brief nv21 to i420
 *
 * @param[in]       pHandle                   Pointer to the HDR object
 * @param[in,out]   yuv                            input nv21 image, output i420 image
 * @param[in]       width                        input image width
 * @param[in]       height                      input image height
 * @return                          refer to the PixSmartHdrStatus
 */
SXS_HDR_API int PixSmartHdrIotNv21ToI420(PixSmartHdrHandle *pHandle, unsigned char *yuv, int width, int height);

/**
 * @brief release
 *
 * @param[in]   pHandle     Pointer to the HDR object
 */
SXS_HDR_API void PixSmartHdrIotRelease(PixSmartHdrHandle *pHandle);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif //PIXSMART_HDR_IOT_H
