template<int I = 20 + 1> struct Box;
inline int check() {
    auto n = sizeof(Box<21>*);
    return n + sizeof(Box<>*);
}
