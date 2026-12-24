#ifndef OPENGLTEMPLATE_NON_COPYABLE_H
#define OPENGLTEMPLATE_NON_COPYABLE_H


// i need to somehow mak this even stronger
class non_copyable
{
protected: //exposes internals to subclasses only

    constexpr non_copyable() = default;
    ~non_copyable() = default;

    // derived classes can choose to be move-only
    non_copyable(non_copyable&&) noexcept = default;
    non_copyable& operator=(non_copyable&&) noexcept = default;

public:
    non_copyable(const non_copyable&) = delete;
    non_copyable& operator=(const non_copyable&) = delete;
};

#endif