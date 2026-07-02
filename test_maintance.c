#include <stdio.h>
#include <unistd.h>
#include <errno.h>

#define __NR_set_var 473
#define __NR_get_var 474

int main() {
    long value = 1;
    long get_value;
    long ret;

    printf("-- Initializing -- \n\n");

    // Executing  SET
    printf("User - Activating the Kernel (SET: %ld)...\n", value);
    ret = syscall(__NR_set_var,value);
    
    if (ret == -1) {
        perror("Error");
        return 1;
    }
    printf("User - SET executed sucessfully!\n\n");

    // Executing GET
    get_value = syscall(__NR_get_var);
    
    if (get_value == -1 && errno != 0) { 
        perror("Error");
        return 1;
    }

    printf("User -  Kernel output:  %ld\n\n", get_value);

    if (value == get_value) {
        printf("The values are equal\n");
    } else {
        printf("The values are different\n");
    }

