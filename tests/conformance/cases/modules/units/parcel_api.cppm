export module parcel_api;
export import parcels;
export template<class T, int M = 2> using Message = parcel::Packet<T, M>;
export template<class T, class U = Message<T>> struct Envelope { U packet; };
