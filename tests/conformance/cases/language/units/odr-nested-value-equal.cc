template<int I = -1> using Erase = int;
template<class U = Erase<>> struct Box { U x; };
inline int check() { return Box<>{21}.x; }
int peer() { return check(); }
