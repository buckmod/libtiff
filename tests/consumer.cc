#include <tiffio.hxx>
#include <sstream>

int main() {
    for (int codec : {COMPRESSION_ADOBE_DEFLATE, COMPRESSION_JPEG, COMPRESSION_LZMA, COMPRESSION_ZSTD})
        if (!TIFFIsCODECConfigured(codec))
            return 1;
    std::ostringstream output;
    TIFF* image = TIFFStreamOpen("image", &output);
    if (!image)
        return 2;
    TIFFSetField(image, TIFFTAG_IMAGEWIDTH, 1);
    TIFFSetField(image, TIFFTAG_IMAGELENGTH, 1);
    TIFFSetField(image, TIFFTAG_BITSPERSAMPLE, 8);
    TIFFSetField(image, TIFFTAG_PHOTOMETRIC, PHOTOMETRIC_MINISBLACK);
    TIFFSetField(image, TIFFTAG_COMPRESSION, COMPRESSION_ZSTD);
    unsigned char pixel = 123;
    int result = TIFFWriteScanline(image, &pixel, 0);
    TIFFClose(image);
    if (result < 0)
        return 3;
    std::istringstream input(output.str());
    image = TIFFStreamOpen("image", &input);
    if (!image)
        return 4;
    pixel = 0;
    result = TIFFReadScanline(image, &pixel, 0);
    TIFFClose(image);
    return result < 0 || pixel != 123;
}
