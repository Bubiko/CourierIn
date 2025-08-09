#include "Courier.h"
#include <cstdlib>
#include <chrono>
#include <format>
#include <iostream>

Courier& Courier::GetInstance()
{
	if (Instance == nullptr)
		Instance = new Courier();
	return *Instance;
}

Courier::Courier()
{
	try
	{
		mysqlx::SessionSettings settings(
			"localhost",     // Host
			33060,           // Port (default for X protocol)
			"root",          // Username
			"1234",           // Password
			"CourierDB"
		);
		Session = new mysqlx::Session(settings);
		this->DBIsConnected = true;
		this->DBError = "None";
	}
	catch (const mysqlx::Error& e)
	{
		this->DBError = e.what();
	}
}

void Courier::RegisterParcel(std::string CountryStart, std::string CountryDest, std::string Address,std::string SenderName, std::string RecvName)
{
	bool TrackingNumberIsUsed = true;
	auto today = std::chrono::system_clock::now();
	std::string date_str = std::format("{:%Y-%m-%d}", today);
	srand(time(0));
	std::string TrackingNumber = "TST" + std::to_string(rand());//Nu stiu sa fac query ul
	while (TrackingNumberIsUsed != false)
	{
		mysqlx::SqlResult TrackingResult = this->Session->sql("select * From TrackingINFO where TrackingID = ?;").bind(TrackingNumber).execute();
		std::vector<mysqlx::Row> rows = TrackingResult.fetchAll();
		if (!rows.empty()) { std::cout << "TrackingID : "<<TrackingNumber<<" is used!\n"; srand(time(0)); TrackingNumber = "TST" + std::to_string(rand());}
		else TrackingNumberIsUsed = false;
	}
	try
	{
		this->Session->sql("INSERT INTO TrackingINFO(TrackingID,TrackingStatus,CountryStart,CountryDestination,Address,SenderName,ReceiverName,SendDate) VALUES(?,?,?,?,?,?,?,?)")
			.bind(TrackingNumber, "1", CountryStart, CountryDest, Address, SenderName, RecvName, date_str).execute();
		std::cout << "YOUR TRACKINGID IS : " << TrackingNumber<<std::endl;
	}
	catch (const mysqlx::Error& err)
	{
		std::cout << err.what();
	}
}

void Courier::TrackingParcel(std::string TrackingNumber)
{
	try 
	{
		mysqlx::SqlResult TrackingResult = this->Session->sql("select * From TrackingINFO where TrackingID = ?;").bind(TrackingNumber).execute();
		std::vector<mysqlx::Row> rows = TrackingResult.fetchAll();
		if (rows.empty()) { std::cout << "No tracking info\n"; return;}
		for (const auto& row : rows) {
			std::cout << "Parcel info\n\nTrackingID: " << row[0] << "\nStatus: " << TrackingStatus(row[1].get<int>())<<"\nCountry start: "<<row[2] << "\nCountry destination: " << row[3]
				<< "\nAddress: " << row[4] << "\nSender name: " << row[5] << "\nReceiver name: "<<row[6] << "\nSend date: "<< row[7] << "\n";
			return;
		}
	}
	catch (const mysqlx::Error& err)
	{
		std::cout << err.what();
	}
}

void Courier::UpdateParcel(std::string TrackingNumber)
{
	{
		mysqlx::SqlResult TrackingResult = this->Session->sql("select * From TrackingINFO where TrackingID = ?;").bind(TrackingNumber).execute();
		std::vector<mysqlx::Row> rows = TrackingResult.fetchAll();
		if (rows.empty()) { std::cout << "No tracking info\n"; return; }
	}
	system("cls"); 
	std::cout << "1.Update address\n2.Update state\n3.Detele tracking record\nop: ";
	int b; std::cin >> b;
	switch (b)
	{
	case 1:
	{
		UpdateParcelAddress(TrackingNumber);
		break;
	}
	case 2:
	{
		UpdateParcelState(TrackingNumber);
		break;
	}
	case 3:
	{
		DeleteParcel(TrackingNumber);
		break;
	}
	default:
		break;
	}

}

std::string Courier::TrackingStatus(int status)
{
	ParcelState e = static_cast<ParcelState>(status);
	switch (e)
	{
	case Courier::Processing:
		return "Processing";
		break;
	case Courier::Tranzit:
		return "Tranzit";
		break;
	case Courier::Deliveded:
		return "Deliveded";
		break;
	case Courier::NotFound:
		return "Not Found";
		break;
	case Courier::Returned:
		return "Returned";
		break;
	default:
		return "IDK";
		break;
	}
}

void Courier::UpdateParcelAddress(std::string& TrackingNumber)
{
	std::string NewAddress;
	std::cout << "New address : "; std::cin >> NewAddress;
	this->Session->sql("UPDATE TrackingINFO SET Address = ? WHERE TrackingID = ? ;").bind(NewAddress,TrackingNumber).execute();
}

void Courier::UpdateParcelState(std::string& TrackingNumber)
{
	std::cout << "1.Processing\n2.Tranzit\n3.Deliveded\n4.NotFound\n5.Returned\nop: ";
	int x; std::cin >> x; if (x < 1 || x>5) x = 4;
	this->Session->sql("UPDATE TrackingINFO SET TrackingStatus = ? WHERE TrackingID = ? ;").bind(x, TrackingNumber).execute();
}
void Courier::DeleteParcel(std::string& TrackingNumber)
{
	this->Session->sql("DELETE FROM TrackingINFO WHERE TrackingID = ? ;").bind(TrackingNumber).execute();
}