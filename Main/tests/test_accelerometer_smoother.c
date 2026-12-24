#include <assert.h>
#include <stdint.h>

#include "../accelerometerSmoother.h"

int main(void) {
    AccelerometerSmoother smoother = {0};
    int16_t x, y, z;

    accelerometerSmootherUpdate(&smoother, 10, 20, 30, &x, &y, &z);
    assert(x == 10 && y == 20 && z == 30);

    accelerometerSmootherUpdate(&smoother, 30, 40, 50, &x, &y, &z);
    assert(x == 20 && y == 30 && z == 40);

    accelerometerSmootherUpdate(&smoother, 50, 60, 70, &x, &y, &z);
    assert(x == 40 && y == 50 && z == 60);

    accelerometerSmootherReset(&smoother);
    accelerometerSmootherUpdate(&smoother, -8, 6, 12, &x, &y, &z);
    assert(x == -8 && y == 6 && z == 12);

    return 0;
}
