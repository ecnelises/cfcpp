export module typed_bridge;
export import generated;
export template<class T> struct Envelope { T value; };
export template<class U> using Packet = Envelope<U>;
export template<class A, class B = Packet<A>> struct Transfer { B packet; };
export template<class T> using Defaulted = Transfer<T>;
export template<class T> using Slot = Packet<const T> *const &;
