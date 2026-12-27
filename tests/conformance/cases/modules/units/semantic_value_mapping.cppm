export module value_mapping;
export template<class T, long A, long B = A + 1> concept Span = sizeof(T) > 0 && A < B;
export template<class T, int X> concept Step = Span<T, X + 1> && true;
