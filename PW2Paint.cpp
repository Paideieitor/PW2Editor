#include "System.h"

#include "Windows/Paint.h"

#include "Utils/FileUtils.h"

#include "Utils/NDS/NCLRFormat.h"
#include "Utils/NDS/NCGRFormat.h"

void Help()
{
    printf("-i -> Image input\n-p -> Palette input\n-si -> Image output\n-sp -> Palette output\n-f -> Flags (256 is Free Mode flag)\n");
}

int main(int argc, char* argv[])
{
    SetWorkingDirectory(argv[0]);

    CreateFolder("Logs");

    string imgPath, palPath, imgSavePath, palSavePath;
    u32 flags = 0;

    for (int arg = 1; arg < argc; ++arg)
    {
        if (strcmp(argv[arg], "-h") == 0)
        {
            Help();
            return 0;
        }
        else if (strcmp(argv[arg], "-i") == 0)
        {
            ++arg;
            imgPath = GetAbsolutePath(argv[arg], true);
        }
        else if (strcmp(argv[arg], "-p") == 0)
        {
            ++arg;
            palPath = GetAbsolutePath(argv[arg], true);
        }
        else if (strcmp(argv[arg], "-si") == 0)
        {
            ++arg;
            imgSavePath = GetAbsolutePath(argv[arg], true);
        }
        else if (strcmp(argv[arg], "-sp") == 0)
        {
            ++arg;
            palSavePath = GetAbsolutePath(argv[arg], true);
        }
        else if (strcmp(argv[arg], "-f") == 0)
        {
            ++arg;
            flags = stoi(argv[arg]);
        }
    }

    ReturnState state = OK;

    Paint* paint = new Paint(imgPath, palPath, imgSavePath, palSavePath, flags);
    state = paint->Init(100, 100, "PW2Paint", DEFAULT_FONT, (float)DEFAULT_FONT_SIZE);
    if (state != OK)
    {
        Log(CRITICAL, "Failed loading Paint!");
        return 0;
    }
    Log(INFO, "Paint Loop");
    while (state == OK)
    {
        state = paint->Update();
        if (state == EXIT)
        {
            // TODO add save before quit
        }
    }
    delete paint;

    Log(INFO, "Paint closed");
    return 0;
}
