#pragma once

#include <cstdint>
#include <cstring>
#include <vector>
#include <string>
#include <mee/utils/vector.hpp>

#define SER_PICK12(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, NAME, ...) NAME

#define SER_W1(c, out, a)                                         serializeValue((c).a, (out));
#define SER_W2(c, out, a, b)                                      SER_W1(c, out, a) SER_W1(c, out, b)
#define SER_W3(c, out, a, b, d)                                   SER_W2(c, out, a, b) SER_W1(c, out, d)
#define SER_W4(c, out, a, b, d, e)                                SER_W3(c, out, a, b, d) SER_W1(c, out, e)
#define SER_W5(c, out, a, b, d, e, f)                             SER_W4(c, out, a, b, d, e) SER_W1(c, out, f)
#define SER_W6(c, out, a, b, d, e, f, g)                          SER_W5(c, out, a, b, d, e, f) SER_W1(c, out, g)
#define SER_W7(c, out, a, b, d, e, f, g, h)                       SER_W6(c, out, a, b, d, e, f, g) SER_W1(c, out, h)
#define SER_W8(c, out, a, b, d, e, f, g, h, i)                    SER_W7(c, out, a, b, d, e, f, g, h) SER_W1(c, out, i)
#define SER_W9(c, out, a, b, d, e, f, g, h, i, j)                 SER_W8(c, out, a, b, d, e, f, g, h, i) SER_W1(c, out, j)
#define SER_W10(c, out, a, b, d, e, f, g, h, i, j, k)              SER_W9(c, out, a, b, d, e, f, g, h, i, j) SER_W1(c, out, k)
#define SER_W11(c, out, a, b, d, e, f, g, h, i, j, k, l)           SER_W10(c, out, a, b, d, e, f, g, h, i, j, k) SER_W1(c, out, l)
#define SER_W12(c, out, a, b, d, e, f, g, h, i, j, k, l, m)        SER_W11(c, out, a, b, d, e, f, g, h, i, j, k, l) SER_W1(c, out, m)

#define SER_R1(c, cur, end, a)                                      deserializeValue((cur), (end), (c).a)
#define SER_R2(c, cur, end, a, b)                                   (SER_R1(c, cur, end, a) && SER_R1(c, cur, end, b))
#define SER_R3(c, cur, end, a, b, d)                                (SER_R2(c, cur, end, a, b) && SER_R1(c, cur, end, d))
#define SER_R4(c, cur, end, a, b, d, e)                             (SER_R3(c, cur, end, a, b, d) && SER_R1(c, cur, end, e))
#define SER_R5(c, cur, end, a, b, d, e, f)                          (SER_R4(c, cur, end, a, b, d, e) && SER_R1(c, cur, end, f))
#define SER_R6(c, cur, end, a, b, d, e, f, g)                       (SER_R5(c, cur, end, a, b, d, e, f) && SER_R1(c, cur, end, g))
#define SER_R7(c, cur, end, a, b, d, e, f, g, h)                    (SER_R6(c, cur, end, a, b, d, e, f, g) && SER_R1(c, cur, end, h))
#define SER_R8(c, cur, end, a, b, d, e, f, g, h, i)                 (SER_R7(c, cur, end, a, b, d, e, f, g, h) && SER_R1(c, cur, end, i))
#define SER_R9(c, cur, end, a, b, d, e, f, g, h, i, j)              (SER_R8(c, cur, end, a, b, d, e, f, g, h, i) && SER_R1(c, cur, end, j))
#define SER_R10(c, cur, end, a, b, d, e, f, g, h, i, j, k)           (SER_R9(c, cur, end, a, b, d, e, f, g, h, i, j) && SER_R1(c, cur, end, k))
#define SER_R11(c, cur, end, a, b, d, e, f, g, h, i, j, k, l)        (SER_R10(c, cur, end, a, b, d, e, f, g, h, i, j, k) && SER_R1(c, cur, end, l))
#define SER_R12(c, cur, end, a, b, d, e, f, g, h, i, j, k, l, m)     (SER_R11(c, cur, end, a, b, d, e, f, g, h, i, j, k, l) && SER_R1(c, cur, end, m))

#define SER_CALL_W(out, c, ...) \
    SER_PICK12(__VA_ARGS__, SER_W12, SER_W11, SER_W10, SER_W9, SER_W8, SER_W7, SER_W6, SER_W5, SER_W4, SER_W3, SER_W2, SER_W1)(c, out, __VA_ARGS__)

#define SER_CALL_R(cur, end, c, ...) \
    SER_PICK12(__VA_ARGS__, SER_R12, SER_R11, SER_R10, SER_R9, SER_R8, SER_R7, SER_R6, SER_R5, SER_R4, SER_R3, SER_R2, SER_R1)(c, cur, end, __VA_ARGS__)

#define SERIALIZE_COMPONENT(CompType, ...)                                     \
    template <>                                                                \
    struct ComponentSerializable<CompType> : std::true_type {};                \
    template <>                                                                \
    inline void writeComponentData<CompType>(const CompType& c,                \
                                             std::vector<uint8_t>& out) { \
        SER_CALL_W(out, c, __VA_ARGS__)                                       \
    }                                                                          \
    template <>                                                                \
    inline bool readComponentData<CompType>(const uint8_t*& cur,          \
                                            const uint8_t* end,           \
                                            CompType& outC) {                  \
        return SER_CALL_R(cur, end, outC, __VA_ARGS__);                       \
    }

#define MAKE_TRIVIALSERIALIZABLE(Type)                                        \
    template <>                                                                \
    struct ComponentSerializable<Type> : std::true_type {};                    \
    template <>                                                                \
    inline void writeComponentData<Type>(const Type& c,                        \
                                         std::vector<uint8_t>& out) {     \
        writeTrivial(c, out);                                                  \
    }                                                                          \
    template <>                                                                \
    inline bool readComponentData<Type>(const uint8_t*& cur,              \
                                        const uint8_t* end,               \
                                        Type& outC) {                          \
        return readTrivial(cur, end, outC);                                    \
    }

template<typename T>
struct ComponentSerializable : std::false_type {};

template<typename T>
inline constexpr bool isComponentSerializable = ComponentSerializable<T>::value;

template<typename T>
void writeComponentData(const T& value, std::vector<uint8_t>& out){

}

template <typename T>
bool readComponentData(const uint8_t*& cur, const uint8_t* end, T& outValue){
    return false;
}

template <typename T>
void serializeValue(const T& val, std::vector<std::uint8_t>& out);

template <typename T>
bool deserializeValue(const std::uint8_t*& cur, const std::uint8_t* end, T& out);

inline void serializeValue(const std::string& str, std::vector<std::uint8_t>& out);
inline bool deserializeValue(const std::uint8_t*& cur, const std::uint8_t* end, std::string& out);


template <typename T>
inline void serializeValue(const std::vector<T>& v, std::vector<std::uint8_t>& out);

template <typename T>
inline bool deserializeValue(const std::uint8_t*& cur, const std::uint8_t* end, std::vector<T>& out);


template <typename T>
inline void serializeValue(const detail::Vector2<T> v, std::vector<std::uint8_t>& out);

template <typename T>
inline bool deserializeValue(const std::uint8_t*& cur, const std::uint8_t* end, detail::Vector2<T>& out);


template <typename T>
void serializeValue(const T& v, std::vector<uint8_t>& out) {
    static_assert(std::is_trivially_copyable_v<T>);
    const std::size_t old = out.size();
    out.resize(old + sizeof(T));
    std::memcpy(out.data() + old, &v, sizeof(T));
}

template <typename T>
bool deserializeValue(const uint8_t*& cur, const uint8_t* end, T& outV) {
    static_assert(std::is_trivially_copyable_v<T>);
    if (static_cast<std::size_t>(end - cur) < sizeof(T)) return false;
    std::memcpy(&outV, cur, sizeof(T));
    cur += sizeof(T);
    return true;
}

inline void serializeValue(const std::string& s, std::vector<uint8_t>& out) {
    std::uint32_t len = static_cast<std::uint32_t>(s.size());
    serializeValue(len, out);
    if (len > 0) {
        const std::size_t old = out.size();
        out.resize(old + len);
        std::memcpy(out.data() + old, s.data(), len);
    }
}

inline bool deserializeValue(const uint8_t*& cur,
                             const uint8_t* end,
                             std::string& out) {
    uint32_t len = 0;
    if (!deserializeValue(cur, end, len)) return false;
    if (static_cast<std::size_t>(end - cur) < len) return false;
    out.assign(reinterpret_cast<const char*>(cur), len);
    cur += len;
    return true;
}

template<typename T>
inline void serializeValue(const std::vector<T>& v, std::vector<uint8_t>& out) {
    uint32_t len = static_cast<uint32_t>(v.size());
    serializeValue(len, out);
    for(auto& value : v){
        serializeValue(value, out);
    }
}

template<typename T>
inline bool deserializeValue(const uint8_t*& cur,
                             const uint8_t* end,
                             std::vector<T>& out) {
    uint32_t len = 0;
    deserializeValue(cur, end, len);
    out.clear();
    if (len > static_cast<std::size_t>(end - cur)) return false;
    out.reserve(len);
    for(int i = 0; i < len; i++){
        T item{};
        if(!deserializeValue(cur, end, item))
            return false;
        out.push_back(std::move(item));
    }
    return true;
}

template <typename T>
inline void serializeValue(const detail::Vector2<T> v, std::vector<std::uint8_t>& out){
    serializeValue(v.x, out);
    serializeValue(v.y, out);
}

template <typename T>
inline bool deserializeValue(const std::uint8_t*& cur, const std::uint8_t* end, detail::Vector2<T>& out){
    return
        deserializeValue(cur, end, out.x) &&
        deserializeValue(cur, end, out.y);
}

