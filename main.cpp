#include <iostream>
#include <memory>
#include <string_view>

#include <leptonica/allheaders.h>
#include <tesseract/baseapi.h>

namespace
{
    struct PixDeleter
    {
        void operator()(Pix *p) const noexcept
        {
            if (p)
            {
                pixDestroy(&p);
            }
        }
    };

    struct TessTextDeleter
    {
        void operator()(char *p) const noexcept
        {
            delete[] p;
        }
    };

    using UniquePix = std::unique_ptr<Pix, PixDeleter>;
    using UniqueTessText = std::unique_ptr<char[], TessTextDeleter>;

    class TessSession
    {
    public:
        TessSession() = default;
        ~TessSession() { api_.End(); }

        TessSession(const TessSession &) = delete;
        TessSession &operator=(const TessSession &) = delete;

        bool init(const char *tessdata, const char *lang)
        {
            return api_.Init(tessdata, lang, tesseract::OEM_LSTM_ONLY) == 0;
        }

        UniqueTessText recognize(Pix *image, tesseract::PageSegMode psm = tesseract::PSM_AUTO)
        {
            api_.SetPageSegMode(psm);
            api_.SetImage(image);
            return UniqueTessText(api_.GetUTF8Text());
        }

    private:
        tesseract::TessBaseAPI api_;
    };

} // namespace

int main(int argc, char *argv[])
{
    const std::string_view image_path = (argc > 1) ? argv[1] : "imagem.png";

    TessSession ocr;
    if (!ocr.init(nullptr, "eng")) { // usa TESSDATA_PREFIX / padrão do sistema
        std::cerr << "Could not initialize tesseract.\n";
        return 1;
    }

    UniquePix image(pixRead(std::string(image_path).c_str()));
    if (!image)
    {
        std::cerr << "Could not read image: " << image_path << '\n';
        return 1;
    }

    const UniqueTessText text = ocr.recognize(image.get());
    std::cout << "OCR output:\n"
              << (text ? text.get() : "") << '\n';
    return 0;
}
