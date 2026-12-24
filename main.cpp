#include <iostream>
#include <QCoreApplication>
#include <tesseract/baseapi.h>
#include <leptonica/allheaders.h>

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    const char *tessdata_path = "/usr/share/tesseract-ocr/5/tessdata"; // ou nullptr
    const char *image_path = (argc > 1) ? argv[1] : "/caminho/para/imagem.png";

    tesseract::TessBaseAPI api;
    if (api.Init(tessdata_path, "eng", tesseract::OEM_LSTM_ONLY))
    {
        std::cerr << "Could not initialize tesseract.\n";
        return 1;
    }

    Pix *image = pixRead(image_path);
    if (!image)
    {
        std::cerr << "Could not read image: " << image_path << "\n";
        api.End();
        return 1;
    }

    api.SetPageSegMode(tesseract::PSM_AUTO);
    api.SetImage(image);

    char *outText = api.GetUTF8Text();
    std::cout << "OCR output:\n"
              << (outText ? outText : "") << std::endl;

    delete[] outText;
    pixDestroy(&image);
    api.End();

    return 0;
}