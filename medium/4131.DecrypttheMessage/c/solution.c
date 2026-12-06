int parse_text(char* s, int* size) {
    int end = 0;
    for (char* c = s; *c; c++) {
        if (*c == '#') {
            (*size)++;
            break;
        }

        (*size)++;
        end++;
    }
    return end;
}
int parse_shift(char* s, int* size) {
    int shift = 0;
    for (char* c = s; *c; c++) {

        if (*c == ' ') {
            (*size)++;
            break;
        }
        (*size)++;
        shift = shift * 10 + (*c) - '0';
    }
    return shift;
}

char* decryptMessage(char* s) {
    int index = 0, offset = 0, pivot = 0;
    size_t n = strlen(s);

    char* arr = calloc(n + 1, 1);
    while (*s) {
        offset = 0;
        int range = parse_text(s, &offset);
        int shift = parse_shift(s + offset, &offset) % 26;
        for (int i = 0; i < range; i++) {
            arr[index + i] = s[i] - shift;
            if (arr[index + i] < 'a')
                arr[index + i] += 26;
        }

        s += offset;
        index += range;
        if (*s)
            arr[index++] = ' ';
    }
    arr[index] = '\0';
    // printf("offset = %d, pivot = %d, index = %d\n", offset, pivot, index);

    return arr;
}