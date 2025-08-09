#include "UI.h"
#include <iostream>

UI& UI::IntInstace()
{
	if (Instance == nullptr)
		Instance = new UI();
	return *Instance;
}

void UI::ShowDBStartUPLog()
{
	std::cout << "Error : " << CourierSession->DBError << "\nConnection Status : " << std::boolalpha << CourierSession->DBIsConnected
	<<std::endl;

}

UI::UI()
{
	this->CourierSession = &Courier::GetInstance();
}

void UI::Show()
{
	int opt;
	std::cout << "1.Register TrackingInfo\n2.Track Parcel\n3.Update Parcel State\nOpt : ";
	std::cin >> opt;
	switch (opt)
	{
	case 1:
	{
		std::string Sender, Receiver, CountryDestination, CountrySender, Address;
		this->ParcelForm(Sender, Receiver, CountryDestination, CountrySender, Address);
		this->CourierSession->RegisterParcel(CountrySender, CountryDestination,Address,Sender,Receiver);
		break;
	}
	case 2:
	{
		std::string TrackingNumber; 
		std::cout << "TrackingID : "; std::cin >> TrackingNumber;
		this->CourierSession->TrackingParcel(TrackingNumber);
		break;
	}
	case 3:
	{
		std::string TrackingNumber;
		std::cout << "TrackingID : "; std::cin >> TrackingNumber;
		this->CourierSession->UpdateParcel(TrackingNumber);
		break;
	}
	default:
		break;
	}
	std::cin.clear();
	system("pause");
	system("cls");
}


void UI::ParcelForm(std::string& Sender, std::string& Receiver, std::string& CountryDestination, std::string& CountrySender, std::string& Address)
{
	std::cout << "Country sender : ";
	std::cin >> CountrySender;
	std::cout << "Country destination : ";
	std::cin >> CountryDestination; std::cin.clear(); std::cin.ignore();
	std::cout << "Address : ";
	std::getline(std::cin, Address);
	std::cout << "Sender : ";
	std::cin >> Sender;
	std::cout << "Receiver : ";
	std::cin >> Receiver;
}

