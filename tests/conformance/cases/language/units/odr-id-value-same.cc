template<class T = int> concept Good = true;
template<class T = int> inline constexpr int number = 21;
inline int check() {
    static_assert(Good<int> && Good<>);
    return number<int> == 21 ? number<> : 0;
}
int peer() { return check(); }
