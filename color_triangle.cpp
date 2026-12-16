// ▀▁▂▃▄▅▆▇█▉▊▋▌▍▎▏▐░▒▓▔▕▖▗▘▙▚▛▜▝▞▟
// \033[38;2;{};{};{}m text color
// \033[48;2;{};{};{}m background color

#include <stdio.h>
#include <vector>

void print(std::vector<std::vector<int>> colors, int n, int size)
{
    int distance = (n - 1) / (size / 4); // No idea why this equation for it works but it does I guess?
    int count = 0;

    for (int i = 1; i < (n - 1) / (size / 8); i += 4) // No idea why THIS equation also works for it but it does I guess
    {
        int offset = i + 2; // Offset for background color

        for (int j = 0; j < distance; ++j)
        {
            printf(" ");
        }

        if (i == 1) // Prints tip of triangle
        {
            printf("\033[38;2;255;0;0m▄\033[0m");
            ++count;
        } else // Prints everything else of triangle
        {
            printf("\033[38;2;%d;%d;%dm▄\033[0m", colors[count + offset][0], colors[count + offset][1], colors[count + offset][2]);
            ++count;

            for (int j = 0; j < i - 2; ++j)
            {
                printf("\033[48;2;%d;%d;%dm\033[38;2;%d;%d;%dm▄\033[0m", colors[count][0], colors[count][1], colors[count][2], colors[count + offset][0], colors[count + offset][1], colors[count + offset][2]);
                ++count;
            }

            printf("\033[38;2;%d;%d;%dm▄\033[0m", colors[count + offset][0], colors[count + offset][1], colors[count + offset][2]);
            ++count;
        }
        
        distance -= 2;
        
        printf("\n");
    }
}

int main()
{
    std::vector<std::vector<int>> colors(0, std::vector<int>(3));

    int size = 128; // For the love of god don't make it not a power of 2
    // Starting and target values
    int r1 = 255, g1 = 0, b1 = 0;
    int r2 = 0,   g2 = 0, b2 = 0;
    
    std::vector<int> rgb = {255, 0, 0};

    colors.push_back(rgb);

    // Increments by 4 so each enumeration adds 4 more colors than the last to make the triangle shape 
    for (int i = 1; i <= size; i += 4) // i starts at 1 because first value was already added
    {
        float t1 = (float)i / size; // lerp weight for r

        int r = r1 * (1 - t1) + r2 * t1; // lerps r towards r2

        for (int j = 0; j < i; ++j) 
        {
            int g {};
            int b {};
            
            float t2 = (float)j / i; // lerp weight for g and b

            g1 = 255 - r;
            b2 = 255 - r;
            
            // lerps
            g = g1 * (1 - t2) + g2 * t2;
            b = b1 * (1 - t2) + b2 * t2;

            rgb = {r, g, b};
            colors.push_back(rgb);
        }
    }

    colors.erase(colors.begin() + 1); // Erases an annoying value that shouldn't be there

    print(colors, ((size * size) / 8) - (size / 4) - 1, size); // Look don't ask where I got this number
    
    return 0;
}