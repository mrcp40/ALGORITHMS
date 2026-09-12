#include <iostream>
#include "GPS.h"

int main()
{
	GPS myGps;
	myGps.AddCity("Powel River",   { 420,605 });
	myGps.AddCity("Vancouver " ,   { 475, 635 });
	myGps.AddCity("Abbotsford",    { 505, 650 });
	myGps.AddCity("Penticton",     { 600, 615 });
	myGps.AddCity("Kelowna",       { 603, 593 });
	myGps.AddCity("Kamloops",      { 570, 555 });
	myGps.AddCity("Nelson",        { 685, 608 });
	myGps.AddCity("Creston",       { 715, 625 });
	myGps.AddCity("Cranbrook",     { 740, 598 });
	myGps.AddCity("Revelstoke",    { 642, 526 });
	myGps.AddCity("Lillooet",      { 512, 556 });
	myGps.AddCity("Prince George", { 447, 376 });
	myGps.AddCity("Burns Lake",    { 375, 362 });
	myGps.AddCity("Smithers",      { 330, 330 });
	myGps.AddCity("Terrace",       { 285, 345 });
	myGps.AddCity("Prince Rupert", { 227, 352 });
	myGps.AddCity("Dawson Creek",  { 550, 268 });
	myGps.AddCity("Fort St.John",  { 530, 243 });
	myGps.AddCity("Fort Nelson",   { 470, 102 });
	myGps.AddCity("Dease Lake",    { 250, 120 });
	myGps.AddCity("Williams Lake", { 500, 475 });
	myGps.AddCity("Quesnel",       { 485, 430 });

	myGps.ConnectCities({ "Prince Rupert", { 227, 352 } }, { "Terrace",       { 285, 345 } });
	myGps.ConnectCities({ "Terrace",       { 285, 345 } }, { "Dease Lake",    { 250, 120 } });
	myGps.ConnectCities({ "Terrace",       { 285, 345 } }, { "Smithers",      { 330, 330 } });
	myGps.ConnectCities({ "Dease Lake",    { 250, 120 } }, { "Fort Nelson",   { 470, 102 } });
	myGps.ConnectCities({ "Fort Nelson",   { 470, 102 } }, { "Fort St.John",  { 530, 243 } });
	myGps.ConnectCities({ "Fort St.John",  { 530, 243 } }, { "Dawson Creek",  { 550, 268 } });
	myGps.ConnectCities({ "Dawson Creek",  { 550, 268 } }, { "Prince George", { 447, 376 } });
	myGps.ConnectCities({ "Prince George", { 447, 376 } }, { "Burns Lake",    { 375, 362 } });
	myGps.ConnectCities({ "Prince George", { 447, 376 } }, { "Quesnel",       { 485, 430 } });
	myGps.ConnectCities({ "Burns Lake",    { 375, 362 } }, { "Smithers",      { 330, 330 } });
	myGps.ConnectCities({ "Quesnel",       { 485, 430 } }, { "Williams Lake", { 500, 475 } });
	myGps.ConnectCities({ "Williams Lake", { 500, 475 } }, { "Lillooet",      { 512, 556 } });
	myGps.ConnectCities({ "Lillooet",      { 512, 556 } }, { "Abbotsford",    { 505, 650 } });
	myGps.ConnectCities({ "Abbotsford",    { 505, 650 } }, { "Vancouver " ,   { 475, 635 } });
	myGps.ConnectCities({ "Vancouver " ,   { 475, 635 } }, { "Powel River",   { 420,605 } });
	myGps.ConnectCities({ "Lillooet",      { 512, 556 } }, { "Kamloops",      { 570, 555 } });
	myGps.ConnectCities({ "Kamloops",      { 570, 555 } }, { "Revelstoke",    { 642, 526 } });
	myGps.ConnectCities({ "Kamloops",      { 570, 555 } }, { "Penticton",     { 600, 615 } });
	myGps.ConnectCities({ "Penticton",     { 600, 615 } }, { "Kelowna",       { 603, 593 } });
	myGps.ConnectCities({ "Kelowna",       { 603, 593 } }, { "Nelson",        { 685, 608 } });
	myGps.ConnectCities({ "Nelson",        { 685, 608 } }, { "Creston",       { 715, 625 } });
	myGps.ConnectCities({ "Creston",       { 715, 625 } }, { "Cranbrook",     { 740, 598 } });
	myGps.ConnectCities({ "Cranbrook",     { 740, 598 } }, { "Revelstoke",    { 642, 526 } });

	Vector<const City*> path;
	float distance = 0;

	distance=myGps.FindPath({ "Vancouver " ,   { 475, 635 } }, { "Cranbrook",     { 740, 598 } }, path);
	std::cout << "Vancouver to Cranbrook:\n";
	for (int i = 0; i < path.Size(); ++i)
	{
		std::cout << path[i]->GetName() << " - ";
	}
	std::cout << "\n";
	std::cout << "Estimated Duration: " << distance / 80 << "h\n";
	std::cout << "\n\n";



	distance = myGps.FindPath({ "Prince Rupert", { 227, 352 } }, { "Kelowna",       { 603, 593 } }, path);
	std::cout << "Prince Rupert to Kelowna:\n";
	for (int i = 0; i < path.Size(); ++i)
	{
		std::cout << path[i]->GetName() << " - ";
	}
	std::cout << "\n";
	std::cout << "Estimated Duration: " << distance / 80 << "h\n";
	std::cout << "\n\n";



	distance = myGps.FindPath({ "Fort Nelson",   { 470, 102 } }, { "Creston",       { 715, 625 } }, path);
	std::cout << "Fort Nelson to Creston:\n";
	for (int i = 0; i < path.Size(); ++i)
	{
		std::cout << path[i]->GetName() << " - ";
	}
	std::cout << "\n";
	std::cout << "Estimated Duration: " << distance / 80 << "h\n";
}
