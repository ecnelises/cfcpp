using Element = long;
template<class T = Element> concept Good = true;
template<class T = Element> inline constexpr int number = 21;
inline int check() { return Good<int> ? number<int> : 0; }
int peer() { return check(); }
