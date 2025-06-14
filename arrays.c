#include <stdio.h>

int main(){
    int length = 65;
    int numbers[length];

    for (int i = 0; i < length; i++) {
        numbers[i] = i;
    }

    size_t len = sizeof(numbers) / sizeof(numbers[0]);
    printf("len: %zu\n", len);
    return 0;
}
