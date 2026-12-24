#include "physics.hpp"
#include <cassert>
int main() {
    assert(heard(700, radialSpeed(10,3,0)) == 700);
    assert(heard(700, radialSpeed(0,3,40)) == 700);
    assert(radialSpeed(3,4,40) == 24);
    assert(radialSpeed(-3,4,-40) == 24);
    assert(std::abs(heard(700,40)-792.41f)<0.01f);
    assert(std::abs(heard(700,-40)-626.89f)<0.01f);
}
