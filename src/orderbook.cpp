#include "orderbook.hpp"

void Orderbook::addOrder(const Order& order)
{
	auto orderPtr = std::make_shared<Order>(order);
	m_orders[order.getOrderId()] = orderPtr;
	if (order.getOrderType() == OrderType::Market)
		executeMarketOrder(order);
	else
		executeLimitOrder(order);
}

void Orderbook::executeMarketOrder(Order order)
{
	Quantity totalFilled{ 0 };
	Price totalCost{ 0.0 };

	if (order.getSide() == Side::Buy)
	{
		while (order.getRemainingQuantity() > 0 && m_asks.size())
		{
			auto& [bestAsk, asks] = *m_asks.begin();
			while (order.getRemainingQuantity() > 0 && asks.size())
			{
				auto& ask = asks.front();
				Quantity quantity = std::min(order.getRemainingQuantity(), ask->getRemainingQuantity());

				order.fill(quantity);
				ask->fill(quantity);

				totalFilled += quantity;
				totalCost += quantity * bestAsk;

				if (ask->isFilled())
				{
					m_orders.erase(ask->getOrderId());
					asks.pop_front();
				}
			}
			if (asks.empty())
				m_asks.erase(bestAsk);
		}
	}
	else
	{
		while (order.getRemainingQuantity() > 0 && m_bids.size())
		{
			auto& [bestBid, bids] = *m_bids.begin();
			while (order.getRemainingQuantity() > 0 && bids.size())
			{
				auto& bid = bids.front();
				Quantity quantity = std::min(order.getRemainingQuantity(), bid->getRemainingQuantity());

				order.fill(quantity);
				bid->fill(quantity);

				totalFilled += quantity;
				totalCost += quantity * bestBid;

				if (bid->isFilled())
				{
					m_orders.erase(bid->getOrderId());
					bids.pop_front();
				}
			}
			if (bids.empty())
				m_bids.erase(bestBid);
		}
	}
	if (totalFilled > 0)
	{
		Price avgPrice = totalCost / totalFilled;
		std::cout << "Filled " << totalFilled << " @ average price " << avgPrice << "\n";
	}
	else
		std::cout << "No fill\n";
}

void Orderbook::executeLimitOrder(Order order)
{
	Quantity totalFilled{ 0 };
	Price totalCost{ 0.0 };

	if (order.getSide() == Side::Buy)
	{
		while (order.getRemainingQuantity() > 0 && m_asks.size() && order.getPrice() >= m_asks.begin()->first)
		{
			auto& [bestAsk, asks] = *m_asks.begin();

			while (order.getRemainingQuantity() > 0 && asks.size())
			{
				auto& ask = asks.front();
				Quantity quantity = std::min(order.getRemainingQuantity(), ask->getRemainingQuantity());

				order.fill(quantity);
				ask->fill(quantity);

				totalFilled += quantity;
				totalCost += quantity * bestAsk;

				if (ask->isFilled())
				{
					m_orders.erase(ask->getOrderId());
					asks.pop_front();
				}
			}
			if (asks.empty())
				m_asks.erase(bestAsk);
		}
		if (order.getRemainingQuantity() > 0)
			m_bids[order.getPrice()].push_back(std::make_shared<Order>(order));
	}
	else
	{
		while (order.getRemainingQuantity() > 0 && m_bids.size() && order.getPrice() >= m_bids.begin()->first)
		{
			auto& [bestBid, bids] = *m_bids.begin();

			while (order.getRemainingQuantity() > 0 && bids.size())
			{
				auto& bid = bids.front();
				Quantity quantity = std::min(order.getRemainingQuantity(), bid->getRemainingQuantity());

				order.fill(quantity);
				bid->fill(quantity);

				totalFilled += quantity;
				totalCost += quantity * bestBid;

				if (bid->isFilled())
				{
					m_orders.erase(bid->getOrderId());
					bids.pop_front();
				}
			}
			if (bids.empty())
				m_asks.erase(bestBid);
		}
		if (order.getRemainingQuantity() > 0)
			m_asks[order.getPrice()].push_back(std::make_shared<Order>(order));
	}
	if (totalFilled > 0) 
	{
		Price avgPrice = totalCost / totalFilled;
		std::cout << "Filled " << totalFilled << " @ average price " << avgPrice << "\n";
	}
	else 
		std::cout << "No fill\n";
}

void Orderbook::print() const
{
	std::cout << "------- ORDER BOOK -------\n";
	std::cout << "BIDS:\n";
	for (const auto& [price, orders] : m_bids) {
		int totalQty = 0;
		for (const auto& o : orders) totalQty += o->getRemainingQuantity();
		std::cout << "Price: " << price << " | Quantity: " << totalQty
			<< " | Orders: " << orders.size() << "\n";
	}

	std::cout << "ASKS:\n";
	for (const auto& [price, orders] : m_asks) {
		int totalQty = 0;
		for (const auto& o : orders) totalQty += o->getRemainingQuantity();
		std::cout << "Price: " << price << " | Quantity: " << totalQty
			<< " | Orders: " << orders.size() << "\n";
	}
	std::cout << "--------------------------\n";
}

bool Orderbook::cancelOrder(OrderId id)
{
	const auto& it = m_orders.find(id);
	if (it == m_orders.end())
		return false;

	auto& order = it->second;
	if (order->getSide() == Side::Buy) {
		auto bookIt = m_bids.find(order->getPrice());
		if (bookIt != m_bids.end()) {
			auto& orderList = bookIt->second;
			for (auto listIt = orderList.begin(); listIt != orderList.end(); ++listIt) {
				if ((*listIt)->getOrderId() == id) {
					orderList.erase(listIt);
					break;
				}
			}
			if (orderList.empty()) {
				m_bids.erase(bookIt);
			}
		}
	}
	else {
		auto bookIt = m_asks.find(order->getPrice());
		if (bookIt != m_asks.end()) {
			auto& orderList = bookIt->second;
			for (auto listIt = orderList.begin(); listIt != orderList.end(); ++listIt) {
				if ((*listIt)->getOrderId() == id) {
					orderList.erase(listIt);
					break;
				}
			}
			if (orderList.empty()) {
				m_asks.erase(bookIt);
			}
		}
	}

	m_orders.erase(it);
	return true;
}
