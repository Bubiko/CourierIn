#include <string>
#include "Courier.h"


class UI
{
public:
	static UI& IntInstace();
	void Show();
	void ShowDBStartUPLog();
private:
	UI();
	void ParcelForm(std::string& Sender, std::string& Receiver, std::string& CountryDestination, std::string& CountrySender, std::string& Address);
	static UI* Instance;
	Courier* CourierSession = nullptr;

};

#pragma once
