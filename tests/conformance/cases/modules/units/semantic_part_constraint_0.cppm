export module semantic_part_constraint:core;

export template <class T>
concept Small = sizeof(T) == 4;
