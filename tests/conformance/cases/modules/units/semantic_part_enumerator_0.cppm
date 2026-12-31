export module semantic_part_enumerator:core;

export enum class Flag : int { On = 2 };
export int add(int, Flag = Flag::On);
