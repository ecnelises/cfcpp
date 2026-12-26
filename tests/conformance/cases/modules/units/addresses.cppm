export module addresses;
export struct Point { int x; int y; };
export struct View { const int *first; const int *last; };
export constexpr Point points[] = {{1, 2}, {3, 4}};
export constexpr int values[] = {10, 20, 30};
export int state = 40;
export constexpr int *counter = &state;
export inline constexpr const int *field = &points[1].x;
export constexpr const Point *item = &points[1];
export constexpr const int *past = values + 3;
export constexpr const int &start = values[0];
export const int &current = state;
export constexpr View tail = {values + 1, values + 3};
export struct Link { const Link *next; };
export constexpr Link head = {&head};
constexpr int distance = 2;
export constexpr const int &length = distance;
export const int *source() { return field; }
#if __cplusplus >= 202603L
export constexpr const void *erased = &points[1].x;
export constexpr const void *erased_string = "ok";
export constexpr const int (*row)[] = &values;
export constexpr const void *erased_row = row;
#endif
