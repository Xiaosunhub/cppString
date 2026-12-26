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

// <CESL/Container/intrusive_list.h> — intrusive doubly linked list (zero per-node allocation)
#ifndef CESL_CONTAINER_INTRUSIVE_LIST_H_
#define CESL_CONTAINER_INTRUSIVE_LIST_H_

#include <CESL/Config.h>
#include <cstddef>
#include <CESL/String/cppString.h>

namespace CESL {
namespace containers {

// Derive from intrusive_list_node to store an element in an intrusive_list.
class intrusive_list_node {
public:
    intrusive_list_node() noexcept = default;
    intrusive_list_node(const intrusive_list_node&) = delete;
    intrusive_list_node& operator=(const intrusive_list_node&) = delete;
    intrusive_list_node* next() const noexcept { return m_next; }
    intrusive_list_node* prev() const noexcept { return m_prev; }
private:
    friend class intrusive_list;
    intrusive_list_node* m_next = nullptr;
    intrusive_list_node* m_prev = nullptr;
};

class intrusive_list {
public:
    intrusive_list() noexcept { m_head.m_next = &m_head; m_head.m_prev = &m_head; }
    ~intrusive_list() { clear(); }
    intrusive_list(const intrusive_list&) = delete;
    intrusive_list& operator=(const intrusive_list&) = delete;

    bool empty() const noexcept { return m_head.m_next == &m_head; }
    std::size_t size() const noexcept { return m_size; }
    intrusive_list_node* front() noexcept { return empty() ? nullptr : m_head.m_next; }
    const intrusive_list_node* front() const noexcept { return empty() ? nullptr : m_head.m_next; }

    void push_front(intrusive_list_node* node)
    {
        if (!node || node->m_next || node->m_prev)
            throw CESL::Invalid_Argument("intrusive_list: null or linked node");
        link(node, &m_head, m_head.m_next);
    }
    void push_back(intrusive_list_node* node)
    {
        if (!node || node->m_next || node->m_prev)
            throw CESL::Invalid_Argument("intrusive_list: null or linked node");
        link(node, m_head.m_prev, &m_head);
    }
    void erase(intrusive_list_node* node)
    {
        if (!node || node->m_next == nullptr || node->m_prev == nullptr)
            throw CESL::Invalid_Argument("intrusive_list: node not linked");
        node->m_prev->m_next = node->m_next;
        node->m_next->m_prev = node->m_prev;
        node->m_next = node->m_prev = nullptr;
        --m_size;
    }
    void clear() noexcept
    {
        while (!empty()) erase(m_head.m_next);
    }

    intrusive_list_node* begin() noexcept { return front(); }
    intrusive_list_node* end() noexcept { return &m_head; }
    const intrusive_list_node* begin() const noexcept { return front(); }
    const intrusive_list_node* end() const noexcept { return &m_head; }

private:
    void link(intrusive_list_node* node,
        intrusive_list_node* prev, intrusive_list_node* next) noexcept
    {
        node->m_prev = prev;
        node->m_next = next;
        prev->m_next = node;
        next->m_prev = node;
        ++m_size;
    }
    intrusive_list_node m_head;
    std::size_t m_size = 0;
};

} // namespace containers
} // namespace CESL

#endif // CESL_CONTAINER_INTRUSIVE_LIST_H_
