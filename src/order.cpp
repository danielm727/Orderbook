#include "order.hpp"

void Order::fill(Quantity quantity)
{
	if (quantity > getRemainingQuantity())
		throw std::logic_error(std::format("Order ({}) cannot be filled for more than its remaining quantity", getOrderId()));

	m_remainingQuantity -= quantity;
}

bool Order::isFilled()
{
	return getRemainingQuantity() == 0;
}