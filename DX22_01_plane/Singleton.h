#pragma once
//
// シングルトンマクロ
//

// シングルトンを作成する際は、このマクロを使用する。

// 機能
// ・インスタンスは常に1つだけ。
// ・生成したインスタンスをどこからでも取得できる。
// ・コピー・ムーブによる複製を禁止する。

#define SINGLETON(ClassName)                        \
public:                                             \
    static ClassName& GetInstance()                 \
    {                                               \
        static ClassName instance;                  \
        return instance;                            \
    }                                               \
                                                    \
    ClassName(const ClassName&) = delete;           \
    ClassName& operator=(const ClassName&) = delete;\
    ClassName(ClassName&&) = delete;                \
    ClassName& operator=(ClassName&&) = delete;