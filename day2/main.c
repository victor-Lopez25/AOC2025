// gcc main.c -o day2.exe
// day2.exe
#define VL_REBUILD_URSELF(bin, src) VL_DEFAULT_REBUILD_URSELF(bin, src), VL_CC_DEBUG_INFO
#define VL_BUILD_IMPLEMENTATION
#include "../vl_build.h"

#include <math.h>

int MathModInt(int x, int y) { return ((x % y) + y) % y; }

int main(int argc, char **argv)
{
    VL_GO_REBUILD_URSELF(argc, argv);

    size_t n;
#ifdef TEST
    char *data = ReadEntireFile("sminput.txt", &n);
#else
    char *data = ReadEntireFile("bginput.txt", &n);
#endif

    bool firstInRange = true;
    view r1;
    s64 v1;

    s64 total = 0;

    s64 val;
    view v = view_FromParts(data, n);
    view delims = VIEW_STATIC("-,\n");
    view_IterateDelimiters(&v, delims, idx, numView, d) {
        if(d == '\n') continue;
        
        view_ParseS64(view_FromParts(numView.items, numView.count), &val, 0);
        if(firstInRange) {
            r1 = numView;
            v1 = val;
            firstInRange = false;
            continue;
        }

        for(s64 vi = v1; vi <= val; vi++) {
            size_t tempMark = temp_save();
            view str = view_FromCstr(temp_sprintf("%lld", vi));
#ifndef PART_ONE
            for(int testIdx = 1; testIdx <= (int)str.count/2; testIdx++) {
                bool ok = true;
                for(size_t i = testIdx; i < str.count && ok; i += testIdx) {
                    for(int j = 0; j < testIdx; j++) {
                        if(str.items[i + j - testIdx] != str.items[i + j]) {
                            ok = false;
                            break;
                        }
                    }
                }
                if(ok) {
                    total += vi;
                    printf("total: %lld\tRepeated: %lld\ttestIdx: %d\n", total, vi, testIdx);
                    break;
                }
            }
#else
            bool ok = true;
            int testIdx = str.count/2;
            if(((str.count/2)*2) != str.count) {
                temp_rewind(tempMark);
                continue;
            }

            for(size_t i = testIdx; i < str.count && ok; i += testIdx) {
                for(int j = 0; j < testIdx; j++) {
                    if(str.items[i + j - testIdx] != str.items[i + j]) {
                        ok = false;
                        break;
                    }
                }
            }
            if(ok) {
                total += vi;
                printf("total: %lld\tRepeated: %lld\ttestIdx: %d\n", total, vi, testIdx);
            }
#endif

            temp_rewind(tempMark);
        }

        printf(VIEW_FMT"-"VIEW_FMT"\n", VIEW_ARG(r1), VIEW_ARG(numView));

        firstInRange = true;
    }

    printf("%lld\n", total);

    return 0;
}

