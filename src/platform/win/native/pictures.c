// decodes image files with the codecs of windows: png, jpeg, gif, bmp, tiff, ico and, where they are
// installed, webp and heif.
#include <windows.h>
#include <wincodec.h>
#include <stdint.h>
#include <stdlib.h>

static HRESULT convert(IWICImagingFactory *factory, IWICBitmapSource *source, uint32_t w, uint32_t h, uint8_t *out, size_t capacity) {
    IWICBitmapScaler *scaler = NULL;
    IWICFormatConverter *converter = NULL;
    HRESULT hr = IWICImagingFactory_CreateBitmapScaler(factory, &scaler);
    if (SUCCEEDED(hr)) hr = IWICBitmapScaler_Initialize(scaler, source, w, h, WICBitmapInterpolationModeFant);
    if (SUCCEEDED(hr)) hr = IWICImagingFactory_CreateFormatConverter(factory, &converter);
    if (SUCCEEDED(hr)) hr = IWICFormatConverter_Initialize(converter, (IWICBitmapSource *)scaler, &GUID_WICPixelFormat32bppRGBA, WICBitmapDitherTypeNone, NULL, 0.0, WICBitmapPaletteTypeCustom);
    if (SUCCEEDED(hr)) hr = IWICFormatConverter_CopyPixels(converter, NULL, w * 4, (UINT)capacity, out);
    if (converter) IWICFormatConverter_Release(converter);
    if (scaler) IWICBitmapScaler_Release(scaler);
    return hr;
}

// info gets the size of the file's image and the size it is reduced to, whose longest side is at most
// `longest`. with room for that many rgba pixels in `out` it also writes them. returns 1 or 0.
int32_t orquestator_picture(const uint8_t *path, size_t len, uint32_t longest, uint8_t *out, size_t capacity, int32_t *info, size_t info_len) {
    if (info_len < 4 || !len || len > 32767 || !longest) return 0;
    wchar_t *wide = calloc(len + 1, sizeof(wchar_t));
    if (!wide) return 0;
    HRESULT com = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);
    IWICImagingFactory *factory = NULL;
    IWICBitmapDecoder *decoder = NULL;
    IWICBitmapFrameDecode *frame = NULL;
    UINT w = 0, h = 0;
    HRESULT hr = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, (const char *)path, (int)len, wide, (int)len) ? S_OK : E_INVALIDARG;
    if (SUCCEEDED(hr)) hr = CoCreateInstance(&CLSID_WICImagingFactory, NULL, CLSCTX_INPROC_SERVER, &IID_IWICImagingFactory, (void **)&factory);
    if (SUCCEEDED(hr)) hr = IWICImagingFactory_CreateDecoderFromFilename(factory, wide, NULL, GENERIC_READ, WICDecodeMetadataCacheOnDemand, &decoder);
    if (SUCCEEDED(hr)) hr = IWICBitmapDecoder_GetFrame(decoder, 0, &frame);
    if (SUCCEEDED(hr)) hr = IWICBitmapFrameDecode_GetSize(frame, &w, &h);
    // a few bytes can claim to be an enormous image.
    if (SUCCEEDED(hr) && (!w || !h || w > 32768 || h > 32768 || (uint64_t)w * h > 120000000)) hr = E_FAIL;
    if (SUCCEEDED(hr)) {
        uint32_t top = w > h ? w : h;
        uint32_t rw = top > longest ? (uint32_t)((uint64_t)w * longest / top) : w;
        uint32_t rh = top > longest ? (uint32_t)((uint64_t)h * longest / top) : h;
        if (!rw) rw = 1;
        if (!rh) rh = 1;
        info[0] = (int32_t)w;
        info[1] = (int32_t)h;
        info[2] = (int32_t)rw;
        info[3] = (int32_t)rh;
        if (capacity) hr = capacity >= (size_t)rw * rh * 4 ? convert(factory, (IWICBitmapSource *)frame, rw, rh, out, capacity) : E_OUTOFMEMORY;
    }
    if (frame) IWICBitmapFrameDecode_Release(frame);
    if (decoder) IWICBitmapDecoder_Release(decoder);
    if (factory) IWICImagingFactory_Release(factory);
    if (SUCCEEDED(com)) CoUninitialize();
    free(wide);
    return SUCCEEDED(hr);
}
