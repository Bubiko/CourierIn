#include <mysqlx/xdevapi.h>
#include <string>
#include <vector>

class Courier
{
public:
	enum ParcelState { Processing =1,Tranzit,Deliveded,NotFound,Returned};
	static Courier& GetInstance();
	std::string DBError;
	bool DBIsConnected = false;
	void RegisterParcel(std::string CountryStart, std::string CountryDest, std::string Address, std::string SenderName, std::string RecvName);
	void TrackingParcel(std::string TrackingNumber);
	void UpdateParcel(std::string TrackingNumber);
private:
	Courier();
	static Courier* Instance;
	mysqlx::Session* Session = nullptr;

	void UpdateParcelAddress(std::string& TrackingNumber);
	void UpdateParcelState(std::string& TrackingNumber);
	void DeleteParcel(std::string& TrackingNumber);
	std::string TrackingStatus(int status);
};
#pragma once
