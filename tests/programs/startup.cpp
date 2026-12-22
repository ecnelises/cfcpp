int logbook;
int note(int v) {
    logbook = logbook * 10 + v;
    return v;
}
struct Entry {
    int n;
    Entry(int id) : n(note(id)) {}
    ~Entry() { note(n); }
};
Entry first(1);
int between = note(2);
Entry last(3);
int main() {
    if (logbook != 123) return 17;
    if (first.n != 1 || between != 2 || last.n != 3) return 19;
    return 42;
}
