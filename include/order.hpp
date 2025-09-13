#pragma once

#include "enums.hpp"
#include "timer.hpp"

using OrderId = std::uint64_t;
using Quantity = std::uint32_t;
using Price = double;

inline OrderId getUniqueId()
{
	static OrderId s_nextId{ 0 };
	return ++s_nextId;
}

class Order
{
public:
	Order(Quantity quantity, Price price, Side side, OrderType orderType, Timestamp t = unix_time())
		: m_orderId{ getUniqueId() }
		, m_initialQuantity{quantity}
		, m_remainingQuantity {quantity}
		, m_price{ price }
		, m_side{ side }
		, m_orderType{ orderType }
		, m_timestamp{ t }
	{
	}

	OrderId getOrderId() const { return m_orderId; }
	Quantity getInitialQuantity() const{ return m_initialQuantity; }
	Quantity getRemainingQuantity() const { return m_remainingQuantity; }
	Quantity getFilledQuantity() const { return m_initialQuantity - m_remainingQuantity; }
	Price getPrice() const { return m_price; }
	Side getSide() const { return m_side; }
	OrderType getOrderType() const { return m_orderType; }
	Timestamp getTime() const { return m_timestamp; }

	void fill(Quantity quantity);

	bool isFilled();

private:
	OrderId m_orderId;
	Quantity m_initialQuantity;
	Quantity m_remainingQuantity;
	Price m_price;
	Side m_side;
	OrderType m_orderType;
	Timestamp m_timestamp;
};

