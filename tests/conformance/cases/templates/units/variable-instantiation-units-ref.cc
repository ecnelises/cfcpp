int item = 42;
template<class T> T &v = item;
template int &v<int>;
