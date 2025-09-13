#include <iostream>
#include "order.hpp"
#include "orderbook.hpp"


int main()
{
	Orderbook orderbook;

	while (true)
	{
		std::cout << "---------------------\n| 1. View Orderbook |\n| 2. Submit Order   |\n---------------------\nChoice: ";
		int action;
		std::cin >> action;
		if (action == 1)
			orderbook.print();
		else if (action == 2)
		{
			int order_type_input;
			Quantity quantity;
			int side_input;
			Price price;

			std::cout << "Enter order type:\n0. Market order\n1. Limit order\nSelection: ";
			std::cin >> order_type_input;
			OrderType order_type = static_cast<OrderType>(order_type_input);

			std::cout << "\nEnter side:\n0. Buy\n1. Sell\nSelection: ";
			std::cin >> side_input;
			Side side = static_cast<Side>(side_input);

			std::cout << "\nEnter order quantity: ";
			std::cin >> quantity;


			if (order_type == OrderType::Market) {
				Order order{ quantity, price=0, side, order_type };

				std::cout << "\nSubmitting market " << ((side == Side::Buy) ? "buy" : "sell")
					<< " order for " << quantity << " units.." << "\n";

				orderbook.addOrder(order);
			}
			else if (order_type == OrderType::Limit) {
				std::cout << "\nEnter limit price: ";
				std::cin >> price;

				Order order{ quantity, price, side, order_type };

				std::cout << "\nSubmitting limit " << ((side == Side::Buy) ? "buy" : "sell")
					<< " order for " << quantity << " units @ $" << price << ".." << "\n";

				orderbook.addOrder(order);
			}
			std::cout << "\n";
		}
	}
}