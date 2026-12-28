export module interop.part;
export import :values;
export int read(values::Quantity q) { return values::value(q); }
