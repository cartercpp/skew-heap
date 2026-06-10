#pragma once

#include <stdexcept>
#include <initializer_list>
#include <concepts>
#include <cstddef>

template <std::totally_ordered ValueType, typename Compare>
	requires requires(Compare cmp, ValueType v) {
		{ cmp(v, v) } -> std::convertible_to<bool>;
	}
class skew_heap
{
private:

	struct Node
	{
		ValueType m_value;
		Node* m_left = nullptr;
		Node* m_right = nullptr;
	};

public:

	// CONSTRUCTORS & STUFF

	skew_heap(Compare cmp = {})
		: m_root{ nullptr }, m_size(0), m_cmp{cmp}
	{
	}

	skew_heap(std::initializer_list<ValueType> data, Compare cmp = {})
		: skew_heap{cmp}
	{
		for (const ValueType& value : data)
			insert(value);
	}

	skew_heap(const skew_heap<ValueType, Compare>&) = delete;
	skew_heap<ValueType, Compare>& operator=(const skew_heap<ValueType, Compare>&) = delete;

	skew_heap(skew_heap<ValueType, Compare>&& other) noexcept
		: m_root{ other.m_root }, m_size{ other.m_size }, m_cmp{ other.m_cmp }
	{
		other.m_root = nullptr;
		other.m_size = 0;
		other.m_cmp = {};
	}

	skew_heap<ValueType, Compare>& operator=(skew_heap<ValueType, Compare>&& other) noexcept
	{
		if (this != &other)
		{
			clear();

			m_root = other.m_root;
			m_size = other.m_size;
			m_cmp = other.m_cmp;

			other.m_root = nullptr;
			other.m_size = 0;
			other.m_cmp = {};
		}

		return *this;
	}

	~skew_heap()
	{
		clear();
	}

	// METHODS & STUFF

	const ValueType& top() const
	{
		if (m_size == 0)
			throw std::runtime_error{ "Heap is empty" };

		return m_root->m_value;
	}

	void pop()
	{
		if (m_size == 0)
			throw std::runtime_error{ "Heap is empty" };

		Node* newRoot = Merge(m_root->m_left, m_root->m_right);
		delete m_root;
		m_root = newRoot;
		--m_size;
	}

	void insert(const ValueType& value)
	{
		Node* node = new Node;
		node->m_value = value;
		m_root = Merge(m_root, node);
		++m_size;
	}

	void merge(skew_heap<ValueType, Compare>&& other)
	{
		m_root = Merge(m_root, other.m_root);
		m_size += other.m_size;

		other.m_root = nullptr;
		other.m_size = 0;
	}

	void clear()
	{
		auto func = [](this const auto& self, Node* node) -> void {
			if (node)
			{
				self(node->m_left);
				self(node->m_right);
				delete node;
			}
		};

		func(m_root);
		m_root = nullptr;
		m_size = 0;
	}

	std::size_t size() const noexcept
	{
		return m_size;
	}

	bool empty() const noexcept
	{
		return m_size == 0;
	}

private:

	Node* Merge(Node* left, Node* right)
	{
		if (!left)
			return right;
		else if (!right)
			return left;

		Node* winner = nullptr;
		Node* loser = nullptr;

		if (m_cmp(left->m_value, right->m_value))
		{
			winner = left;
			loser = right;
		}
		else
		{
			winner = right;
			loser = left;
		}

		Node* temp = winner->m_right = Merge(winner->m_right, loser);
		winner->m_right = winner->m_left;
		winner->m_left = temp;

		return winner;
	}

	Node* m_root;
	std::size_t m_size;
	Compare m_cmp;
};