template<class T> thread_local T v = 42;
template thread_local int v<int>;
