namespace A {
template<class T> T v = 42;
}
template int A::v<int>;
