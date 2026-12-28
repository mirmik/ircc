#include <ircc/ircc.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    const char *keys[] = {
        "/quote\"key",
        "/slash\\nkey",
        "/trigraph?" "?/",
        "/utf8/\320\272\321\203" "7",
    };
    for (size_t i = 0; i < sizeof(keys) / sizeof(keys[0]); ++i)
    {
        size_t size = 0;
        const char *value = ircc_c_string(keys[i], &size);
        if (!value || size != 15 || memcmp(value, "HelloUnderWorld", 15))
        {
            fprintf(stderr, "Key did not round-trip: %s\n", keys[i]);
            return 1;
        }
    }
    return ircc_name_by_no(4) != NULL || ircc_c_string("/hello", NULL) != NULL;
}
