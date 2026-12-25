template<class T = int> struct First;
template<class T = int> struct Second;
inline int check() {
    return sizeof(First<>*) + sizeof(Second<>*);
}
