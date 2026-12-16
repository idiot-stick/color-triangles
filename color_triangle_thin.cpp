#include <stdio.h>
#include <vector>

void print(std::vector<std::vector<int>> colors, int width, int n)
{
    int distance = (n - 1) / 2;
    int count = 1;
    
    for (int i = 1; i < n; i += 2)
    {
        for (int j = 0; j < distance; ++j)
        {
            printf(" ");
        }
        
        for (int j = 0; j < i; ++j)
        {
            printf("\033[38;2;%d;%d;%dm█\033[0m", colors[count][0], colors[count][1], colors[count][2]);
            ++count;
        }
        --distance;
        
        printf("\n");
    }
}

int main()
{
    std::vector<std::vector<int>> colors(0, std::vector<int>(3));

    int n = 64;
    int r1 = 255, g1 = 0, b1 = 0;
    int r2 = 0,   g2 = 0, b2 = 0;
    
    std::vector<int> rgb = {255, 0, 0};
    colors.push_back(rgb);

    for (int i = 1; i <= n; i += 2)
    {
        float t1 = (float)i / n;

        int r = r1 * (1 - t1) + r2 * t1;
        int g {};
        int b {};

        for (int j = 0; j < i; ++j)
        {
            float t2 = (float)j / i;

            g1 = 255 - r;
            b2 = 255 - r;

            g = g1 * (1 - t2) + g2 * t2;
            b = b1 * (1 - t2) + b2 * t2;

            rgb = {r, g, b};
            colors.push_back(rgb);
        }
    }
    
    rgb = {0, 0, 255};
    colors.push_back(rgb);

    print(colors, ((n + 1) * ((n + 1) / 4)) + 2, n);
    
    return 0;
}


