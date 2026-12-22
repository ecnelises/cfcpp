struct Guard {
    int& p;
    Guard(int& r) : p(r) {}
    ~Guard() { ++p; }
};
int main() {
    int n = 0;
    for (int i = 0; i < 5; i++) {
        Guard g(n);
        if (i == 2) continue;
        if (i == 3) break;
    }
    return n;
}
