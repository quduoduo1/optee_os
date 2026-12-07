#include <stdint.h>
#include <stddef.h>
#include <stdio.h>

#include "rse_crypto_defs.h"

int main(void)
{
    struct rse_crypto_pack_iovec iov = {
        .function_id = RSE_CRYPTO_GENERATE_RANDOM_SID,
    };

    const unsigned char *p =
        (const unsigned char *)&iov;

    printf("/* Generated from local TF-A Crypto ABI */\n");
    printf("static const uint8_t crypto_request[] = {\n");

    for (size_t i = 0; i < sizeof(iov); i++) {
        printf("0x%02x,", p[i]);

        if ((i + 1) % 8 == 0)
            printf("\n");
    }

    printf("\n};\n");

    fprintf(stderr,
            "Crypto ABI size=%zu function_id offset=%zu\n",
            sizeof(iov),
            offsetof(struct rse_crypto_pack_iovec,
                     function_id));

    return 0;
}
