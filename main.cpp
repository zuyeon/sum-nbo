#include <stdio.h>
#include <stdint.h>

#include <arpa/inet.h>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("syntax : sum-nbo <file1> [<file2>...]\n");
        return 1;
    }

    uint32_t sum = 0;

    for (int i = 1; i < argc; i++) {
        FILE* fp = fopen(argv[i], "rb");

	// file can not open X
        if (fp == NULL) {
            printf("cannot open %s\n", argv[i]);
            return 1;
        }

        uint32_t n;
        size_t read_size = fread(&n, 1, 4, fp);
        fclose(fp);
	
	// file can not read 4byte
        if (read_size != 4) {
            printf("cannot read 4 bytes from %s\n", argv[i]);
            return 1;
        }

        n = ntohl(n);

        if (i > 1) {
            printf(" + ");
        }

        printf("%u(0x%08x)", n, n);

        sum += n;
    }

    printf(" = %u(0x%08x)\n", sum, sum);

    return 0;
}
