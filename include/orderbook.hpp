#pragma once

#include <iostream>
#include <map>
#include <unordered_map>
#include <algorithm>
#include <memory>
#include "order.hpp"

using OrderPointer = std::shared_ptr<Order>;
using OrderPointers = std::list<OrderPointer>;

class Orderbook
{
public:
	void addOrder(const Order& order);

	void print() const;

	bool cancelOrder(OrderId id);
private:
	void executeMarketOrder(Order order);
	void executeLimitOrder(Order order);
	
	std::map<Price, OrderPointers, std::greater<Price>> m_bids;
	std::map<Price, OrderPointers, std::less<Price>> m_asks;
	std::unordered_map<OrderId, std::shared_ptr<Order>> m_orders;


};
