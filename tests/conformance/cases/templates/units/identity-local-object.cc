static int value;
template<int *P> int next() { return ++*P; }
template<int *P> struct State { static int get() { return ++*P; } };
int peer() { value = 14; return next<&value>() + State<&value>::get(); }
