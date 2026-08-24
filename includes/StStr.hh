#pragma once

#if defined(__SIZE_TYPE__)
#define ststr_len_t __SIZE_TYPE__
#else
#define ststr_len_t unsigned long long
#endif

template <ststr_len_t N>
struct StStrEnc
{
    char data[N];
};

template <ststr_len_t N>
consteval StStrEnc<N> ststr_encrypt(const char (&src)[N], unsigned char key)
{
    StStrEnc<N> out{};
    for (ststr_len_t i = 0; i < N; i++)
        out.data[i] = (char)((unsigned char)src[i]
                             ^ (unsigned char)(key + (unsigned char)i));
    return out;
}

#define STSTR_RUNTIME_KEY                                              \
    constexpr unsigned char ststr_k =                                  \
        (unsigned char)(__LINE__ * 37 + 11);                           \
    volatile unsigned ststr_v = (unsigned)(__LINE__ * 37 + 11);        \
    const unsigned char ststr_rk = (unsigned char)                     \
        (ststr_k ^ (unsigned char)(ststr_v                             \
                                   - (unsigned)(__LINE__ * 37 + 11)));

#define STSTR_DECRYPT                                                  \
    char* ststr_buf =                                                  \
        (char*)STSTR_ALLOCA(sizeof(ststr_e.data));                     \
    for (ststr_len_t i = 0; i < sizeof(ststr_e.data); i++)             \
        ststr_buf[i] =                                                 \
            ststr_e.data[i]                                            \
            ^ (char)(ststr_rk + (unsigned char)i);                     \
    ststr_buf[sizeof(ststr_e.data) - 1] = '\0';

#if defined(_MSC_VER) && !defined(__clang__)

#define StStr(str)                                                     \
    []()                                                               \
    {                                                                  \
        STSTR_RUNTIME_KEY                                              \
        constexpr auto ststr_e = ststr_encrypt((str), ststr_k);        \
        STSTR_DECRYPT                                                  \
        return (const char*)ststr_buf;                                 \
    }()

#else

#define STSTR_ALLOCA __builtin_alloca

#define StStr(str)                                                     \
    ({                                                                 \
        STSTR_RUNTIME_KEY                                              \
        constexpr auto ststr_e = ststr_encrypt((str), ststr_k);        \
        STSTR_DECRYPT                                                  \
        (const char*)ststr_buf;                                        \
    })

#endif
