template<class T> static T v = 15;
int *address() { return &v<int>; }
