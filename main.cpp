#include <iostream>
#include "BiList.h"

int main() {
    int nums[] = {1,2,3,4,5,6,7,8,9,10};
    size_t n = 10;

    BiList<int>* fake = make_fake<int>();

    convert(fake, nums, n);

    print_forward(fake);
    print_backward(fake);

    push_front(fake, 100);
    push_back(fake, 200);
    pop_front(fake);
    pop_back(fake);

    print_forward(fake);

    destroy(fake);
    fake = nullptr;

    return 0;
}