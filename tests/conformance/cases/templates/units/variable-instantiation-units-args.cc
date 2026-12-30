template<int... I> int v = (0 + ... + I);
template int v<20, 22>;
