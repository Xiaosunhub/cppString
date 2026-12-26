// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Ender_
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.

// <CESL/Utility/factory.h> — keyed abstract factory with registration
#ifndef CESL_UTILITY_FACTORY_H_
#define CESL_UTILITY_FACTORY_H_

#include <CESL/String/cppString.h>
#include <functional>
#include <memory>
#include <unordered_map>

namespace CESL {
namespace utility {

template <class Key, class Base, class... Args>
class Factory {
public:
    using Creator = std::function<std::unique_ptr<Base>(Args...)>;

    bool register_type(const Key& key, Creator creator)
    {
        if (!creator) throw CESL::Invalid_Argument("utility: null factory creator");
        return m_creators.emplace(key, std::move(creator)).second;
    }
    std::unique_ptr<Base> create(const Key& key, Args... args) const
    {
        auto it = m_creators.find(key);
        if (it == m_creators.end()) return nullptr;
        return it->second(std::forward<Args>(args)...);
    }
    bool contains(const Key& key) const noexcept
    { return m_creators.find(key) != m_creators.end(); }
    std::size_t size() const noexcept { return m_creators.size(); }
    void clear() noexcept { m_creators.clear(); }

private:
    std::unordered_map<Key, Creator> m_creators;
};

} // namespace utility
} // namespace CESL

#endif // CESL_UTILITY_FACTORY_H_
