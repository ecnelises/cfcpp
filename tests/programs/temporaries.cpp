struct Count {
    int* alive;
    int value;
    constexpr Count(int& counter, int n) : alive(&counter), value(n) { ++*alive; }
    constexpr Count(const Count& c) : alive(c.alive), value(c.value) { ++*alive; }
    constexpr ~Count() { --*alive; }
    constexpr int get() const { return value; }
};
constexpr int passed(Count c) {
    ++c.value;
    return c.value + *c.alive;
}
constexpr Count make(int& counter) {
    return Count(counter, 10);
}
constexpr int probe(bool b) {
    int alive = 0;
    {
        const Count& first = make(alive);
        const int& second = Count(alive, 20).value;
        if (alive != 2 || second != 20 || first.value != 10) return 1;
        if (passed(first) != 14 || first.value != 10) return 2;
        if (alive != 2) return 3;
        int n = 0;
        int during = ((n = b ? Count(alive, 2).get() : Count(alive, 1).get()), alive);
        if (alive != 2 || during != 3 || n != (b ? 2 : 1)) return 4;
        if (b && Count(alive, 1).get() != 0 && alive != 3) return 5;
        if (alive != 2) return 6;
        auto other = b ? Count(alive, 2) : make(alive);
        if (alive != 3 || other.value != (b ? 2 : 10)) return 7;
    }
    return alive;
}
static_assert(probe(false) == 0 && probe(true) == 0);
int main() {
    return probe(true) + probe(false);
}
