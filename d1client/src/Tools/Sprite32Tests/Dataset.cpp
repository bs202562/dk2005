// Offline learning examples only. The client and asset build have no torch dependency.
#include <raylib.h>
#include <algorithm>
#include <array>
#include <fstream>
#include <random>

int dataset(int count, char** paths)
{
    std::ofstream out("training.bin",std::ios::binary);
    std::mt19937 rng(2005);
    for (int i=0;i<count;++i)
    {
        Image image = LoadImage(paths[i]);
        if (image.width < 16 || image.height < 16) return 1;
        auto* colors = LoadImageColors(image);
        for (int k=0;k<160000;++k)
        {
            const int x=rng()%(image.width-12), y=rng()%(image.height-12), ch=rng()%3;
            std::array<unsigned char,25> sample{};
            int lo=255,hi=0;
            for(int j=0;j<9;++j)
            {
                int sum=0;
                for(int t=0;t<16;++t)
                {
                    Color p=colors[(y+j/3*4+t/4)*image.width + x+j%3*4+t%4];
                    unsigned char v=ch==0?p.r:ch==1?p.g:p.b;
                    if (j==4) sample[9+t]=v;
                    sum+=v;
                }
                sample[j]=(sum+8)/16;
                lo=std::min(lo,int(sample[j]));
                hi=std::max(hi,int(sample[j]));
            }
            if (hi-lo>=12)
                out.write(reinterpret_cast<const char*>(sample.data()),sample.size());
        }
        UnloadImageColors(colors);
        UnloadImage(image);
    }
    return out ? 0 : 1;
}
