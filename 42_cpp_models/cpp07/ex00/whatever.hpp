#ifndef WHATEVER_HPP
#define WHATEVER_HPP

template <typename SWAP_TMP>
void swap(SWAP_TMP &a, SWAP_TMP &b) {
    SWAP_TMP c = a;
    a = b;
    b = c;

}

template <typename MIN_TMP>
MIN_TMP min(MIN_TMP &a, MIN_TMP &b) {
    return (a < b) ? a : b;
}

template <typename MAX_TMP> MAX_TMP max(MAX_TMP &a, MAX_TMP &b) {
    return (a > b) ? a : b;
}

#endif