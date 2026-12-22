#include <cstdio>
int main() {
    char b[32];
    std::snprintf(b, 32, "%+08d/%#x", 42, 255u);
    std::printf("'%s' %d %zu %lld %.3f %.6g %%\n", b, -12, std::size_t(99), -1024LL, 0.125, 1e-8);
}
