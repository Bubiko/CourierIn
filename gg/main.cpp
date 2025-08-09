#include "UI.h"

Courier* Courier::Instance = nullptr;

UI* UI::Instance = nullptr;

//MERGE SA O FACI SA DEA REMENBER LA CURRENT TRACKINGID SI SA FIE UN SINGUR QUERY da e sila

int main()
{
	UI* UserInterface = &UI::IntInstace();
	UserInterface->ShowDBStartUPLog();

	while (true)
	{
		UserInterface->Show();
	}
	return 0;
}