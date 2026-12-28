export module semantic_adl_pack;

export template<class... T> int run(T... x) { return pick(x...); }
