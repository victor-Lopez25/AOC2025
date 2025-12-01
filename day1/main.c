//#define VICLIB_PATH "../viclib.h"
#define VL_BUILD_IMPLEMENTATION
#include "../vl_build.h"

#include <math.h>

int MathModInt(int x, int y) { return ((x % y) + y) % y; }

int main(int argc, char **argv)
{
    VL_GO_REBUILD_URSELF(argc, argv);

//    printf("%d\n", MathModInt(-10, 100));
//    return 0;

    size_t n;
    char *data = ReadEntireFile("bginput.txt", &n);

    int dial = 50;
    int res1 = 0;
    int res2 = 0;

    s64 val;
    view v = view_FromParts(data, n);
    view_IterateLines(&v, lineIdx, line) {
        view_ParseS64(view_FromParts(line.items + 1, line.count - 1), &val, 0);

        int to0;
        if(line.items[0] == 'L') {
            to0 = dial;
            //dial = (dial - val) % 100;
            dial = MathModInt((dial - val), 100);
        } else {
            to0 = 100 - dial;
            //dial = (dial + val) % 100;
            dial = MathModInt((dial + val), 100);
        }
        
        if(to0 == 0) to0 = 100; // don't repeat 0s when starting at 0
        if(val >= to0) res2 += 1 + (val - to0) / 100;

        if(dial == 0) res1++;
    }

    printf("%d\n%d\n", res1, res2);

    return 0;
}
