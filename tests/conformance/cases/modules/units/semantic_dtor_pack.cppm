export module semantic_dtor_pack;
export template<class... T> void end(T *...p) { (p->~T(), ...); }
