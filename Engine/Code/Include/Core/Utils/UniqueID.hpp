#pragma once

#include <vector>

#include "CoreModule.hpp"

BEGIN_NAMESPACE_CORE

template<typename Tag>
struct KHandle
{
    static constexpr uint32_t INDEX_BITS = 20;
    static constexpr uint32_t GEN_BITS   = 12;
    static constexpr uint32_t INDEX_MASK = (1u << INDEX_BITS) - 1u;
    static constexpr uint32_t GEN_MASK   = (1u << GEN_BITS) - 1u;
    static constexpr uint32_t INVALID_ID = UINT32_MAX;

    uint32_t raw = INVALID_ID;

    constexpr KHandle() noexcept = default;
    constexpr KHandle(uint32_t index, uint32_t generation) noexcept
        : raw(((generation & GEN_MASK) << INDEX_BITS) | (index & INDEX_MASK)) {}

    constexpr uint32_t GetIndex() const noexcept      { return raw & INDEX_MASK; }
    constexpr uint32_t GetGeneration() const noexcept { return (raw >> INDEX_BITS) & GEN_MASK; }
    constexpr bool IsValid() const noexcept           { return raw != INVALID_ID; }

    constexpr bool operator==(const KHandle&) const noexcept = default;

    static const KHandle Invalid;
};

template<typename HandleType>
class IDAllocator
{
public:
    HandleType Allocate()
    {
        uint32_t index;
        if (!m_freeIndices.empty())
        {
            index = m_freeIndices.back();
            m_freeIndices.pop_back();
        }
        else
        {
            index = static_cast<uint32_t>(m_generations.size());
            m_generations.push_back(1);
        }
        return HandleType(index, m_generations[index]);
    }

    void Free(HandleType handle)
    {
        if (!IsAlive(handle)) return;

        uint32_t index = handle.GetIndex();
        m_generations[index]++;
        m_freeIndices.push_back(index);
    }

    bool IsAlive(HandleType handle) const noexcept
    {
        if (!handle.IsValid()) return false;
        uint32_t index = handle.GetIndex();
        return index < m_generations.size() && m_generations[index] == handle.GetGeneration();
    }

private:
    std::vector<uint32_t> m_generations;
    std::vector<uint32_t> m_freeIndices;
};

template<typename Tag>
inline constexpr KHandle<Tag> KHandle<Tag>::Invalid{};

END_NAMESPACE_CORE

template<typename Tag>
struct std::hash<Kayou::Core::KHandle<Tag>>
{
    std::size_t operator()(const Kayou::Core::KHandle<Tag>& handle) const noexcept
    {
        return std::hash<uint32_t>{}(handle.raw);
    }
};