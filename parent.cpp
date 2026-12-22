#include<iostream>
#include<fstream>
#include<vector>
#include<random>
#include<Windows.h>
#include<chrono>
#include<string>

using namespace std;


struct fileData {
	int numNames=0;
	int numConditions=0;
	vector<string> names;
	vector<float> heights;
	vector<int> conditions; 
};

struct bestOrder {
	int paradox = 0;
	vector<float> heightsOrder;
	int childeIndex = 0;
};


fileData readMainFile();
int extractNumFromConditon(string);

bool timer(int);

void readResult(int , vector<bestOrder>& , fileData , float* );
bestOrder findBestAnswer(int,int,vector<bestOrder>);

void menu();
void printBestOrder();
void printFullOrders();
void printAllParadox();

vector<bestOrder> fullResult;
bestOrder bestAnswer;

int main() {
	fileData data = readMainFile();


	SYSTEM_INFO core;
	GetSystemInfo(&core);
	int logicalProcess = core.dwNumberOfProcessors;

	STARTUPINFO s;
	PROCESS_INFORMATION p;

	ZeroMemory(&s, sizeof(s));
	s.cb = sizeof(s);
	ZeroMemory(&p, sizeof(p));


	///////////////////////////////////////////////////////////////

	TCHAR NameInfo[] = TEXT("OSpInfo");
	HANDLE info = CreateFileMapping(INVALID_HANDLE_VALUE, NULL, PAGE_READWRITE, 0, 4*sizeof(int), NameInfo);

	if (!info) {
		exit(-1);
	}

	TCHAR NameHeights[] = TEXT("OSpHeights");
	HANDLE heights = CreateFileMapping(INVALID_HANDLE_VALUE, NULL, PAGE_READWRITE, 0, data.numNames *  sizeof(float), NameHeights);

	if (!heights) {
		exit(-1);
	}

	TCHAR NameResualt[] = TEXT("OSpRes");
	HANDLE resualt = CreateFileMapping(INVALID_HANDLE_VALUE, NULL, PAGE_READWRITE, 0, logicalProcess * ((data.numNames) + 1) * sizeof(float), NameResualt);

	if (!resualt) {
		exit(-1);
	}

	TCHAR NameConditions[] = TEXT("OSpCond");
	HANDLE Conditions = CreateFileMapping(INVALID_HANDLE_VALUE, NULL, PAGE_READWRITE, 0, 3 * data.numConditions * sizeof(int), NameConditions);

	if (!Conditions) {
		exit(-1);
	}

	int* bufInfo = (int*)MapViewOfFile(info, FILE_MAP_ALL_ACCESS, 0, 0, 4 * sizeof(int));
	if (!bufInfo) {
		cout << "we have a problem when trying open memory(INFO)....";
		CloseHandle(info);
		exit(-1);
	}

	float* bufHeights = (float*)MapViewOfFile(heights, FILE_MAP_ALL_ACCESS, 0, 0, data.numNames * sizeof(float));
	if (!bufHeights) {
		cout << "we have a problem when trying open memory(height)....";
		CloseHandle(heights);
		exit(-1);
	}
	
	float* bufResualt = (float*)MapViewOfFile(resualt, FILE_MAP_ALL_ACCESS, 0, 0, logicalProcess * ((data.numNames) + 1) * sizeof(float));
	if (!bufResualt) {
		cout << "we have a problem when trying open memory(resualt)....";
		CloseHandle(resualt);
		exit(-1);
	}

	int* bufConditions = (int*)MapViewOfFile(Conditions, FILE_MAP_ALL_ACCESS, 0, 0, 3 * data.numConditions * sizeof(int));
	if (!bufConditions) {
		cout << "we have a problem when trying open memory(conditions)....";
		CloseHandle(Conditions);
		exit(-1);
	}

	///////////////////////////////////////////////////////////////
	for (int i = 0; i < data.numNames; ++i) {
		bufHeights[i] = data.heights[i];
	}

	for (int i = 0; i < (data.numConditions*3); ++i) {
		bufConditions[i] = data.conditions[i];
	}

	for (int i = 0; i < logicalProcess; ++i) {
		bufResualt[i * (data.numNames + 1)] = (data.numConditions + 1);
	}

	bool timerFlag = 1;
	bufInfo[0] = data.numNames;	
	bufInfo[1] = data.numConditions;
	bufInfo[2] = logicalProcess;
	bufInfo[3] = timerFlag;

	///////////////////////////////////////////////////////////////
	int timeAsSecond = 0;
	cout << "inpt a time for run (seconds):\n";
	cin >> timeAsSecond;
	system("cls");
	///////////////////////////////////////////////////////////////

	vector<HANDLE> hProc;

	for (int i = 0;i < logicalProcess;i++) {
		TCHAR cmd[128];
			//wsprintf(cmd, TEXT("C:\\Users\\SHARIF\\Desktop\\OS projects\\OS proj 1\\childe\\childe\\x64\\Release\\childe.exe %d"), i);
			wsprintf(cmd, TEXT("childe.exe"), i);

			bool b = CreateProcess(TEXT("childe.exe"), cmd, NULL, NULL, FALSE, 0, NULL, NULL, &s, &p);

			if (!b)
			{
				cout << "Create Process failed" << endl;
				return 1;
			}

			hProc.push_back(p.hProcess);
			CloseHandle(p.hThread);
	}

	///////////////////////////////////////////////////////////////


	int tempTime = timeAsSecond ;
	while (timer(timeAsSecond )) {

		cout << "loading    ( " << tempTime << " sec ) ";
		tempTime--;
		if (tempTime == 0)break;
		Sleep(1000);
		system("cls");

		cout << "loading.   ( " << tempTime << " sec ) ";
		tempTime--;
		if (tempTime == 0)break;
		Sleep(1000);
		system("cls");

		cout << "loading..  ( " << tempTime << " sec ) ";
		tempTime--;
		if (tempTime == 0)break;
		Sleep(1000);
		system("cls");

		cout << "loading... ( " << tempTime << " sec ) ";
		tempTime--;
		if (tempTime == 0)break;
		Sleep(1000);
		system("cls");

	}
	system("cls");

	bufInfo[3] = !timerFlag;

	for (int i = 0; i < logicalProcess; i++) {
		WaitForSingleObject(hProc[i], INFINITE);
		CloseHandle(hProc[i]);
	}

	for (int i = 0;i < logicalProcess;i++) {

		readResult(i,fullResult,data,bufResualt);
	}

	bestAnswer = findBestAnswer(logicalProcess, data.numConditions, fullResult);


	menu();

	return 0;;
}

///////////////////////////////////////////////////////////////

fileData readMainFile() {

	ifstream file("C:\\Users\\SHARIF\\Desktop\\OS projects\\OS proj 1\\test.txt");

	if (!file) {
		cout << "we have a problem when trying open file....";
		exit(-1);
	}
	fileData data;

	int numNames, numConditions;

	file >> numNames;
	file >> numConditions;
	string name;
	float height;

	string cond;

	data.numNames = numNames;
	data.numConditions = numConditions;

	for (int i = 0; i < numNames; ++i) {
		file >> name;
		data.names.push_back(name);
	}

	for (int i = 0; i < numNames; ++i) {
		file >> height;
		data.heights.push_back(height);
	}

	for (int i = 0; i < 3*numConditions; ++i) {
		file >> cond;
		data.conditions.push_back(extractNumFromConditon(cond));
	}

	file.close();
	return data;
}

bool timer(int seconds)
{
	static bool started = false;
	static auto start = chrono::steady_clock::now();

	if (!started) {
		start = chrono::steady_clock::now();
		started = true;
	}

	auto pass = chrono::steady_clock::now() - start;

	if (pass < chrono::seconds(seconds))
		return true;

	started = false;
	return false;
}

int extractNumFromConditon(string str) {

	return stoi(str.substr(1));

}

void readResult(int childeIndex, vector<bestOrder>& answer, fileData data,float* bufResualt)
{
	bestOrder temp;
	temp.paradox = bufResualt[(childeIndex * (data.numNames + 1))];


	for (int i = 1;i < data.numNames + 1;i++) {

		temp.heightsOrder.push_back(bufResualt[(childeIndex * (data.numNames + 1)) + i]);

	}
	answer.push_back(temp);
}

bestOrder findBestAnswer(int childeCount,int mostParadox,vector<bestOrder> fullResualt)
{
	bestOrder bestAnswer;
	bestAnswer.paradox = mostParadox+1;
	int bestIndex = -1;
	for (int i = 0;i < childeCount;i++) {
		if (fullResualt[i].paradox < bestAnswer.paradox) {
			bestAnswer.paradox = fullResualt[i].paradox;
			bestIndex = i;
		}
	}
	if (bestIndex == -1) {
		cout << "ERR_404.............";
		exit(-1);
	}

	bestAnswer.heightsOrder = fullResualt[bestIndex].heightsOrder;
	bestAnswer.childeIndex = bestIndex;
	return bestAnswer;
}

void menu() {

	while(1) 
	{
		cout << "the lowest paradox = >> " << bestAnswer.paradox << " <<\n\n";

		cout << "1. Show the best heights order\n";
		cout << "2. show full childes heights orders\n";
		cout << "3. show paradox for each childe\n";
		cout << "0. Exit\n";
		int menuIndex = 0;
		cin >> menuIndex;
		switch (menuIndex)
		{
		case 1:printBestOrder();break;
		case 2:printFullOrders();break;
		case 3:printAllParadox();break;
		case 0:exit(0);
		default:
			cout << "Invalid index choice....\n";
			break;
		}
	}
}

void printBestOrder() {
	system("cls");
	cout << "the best heights order from childe >>"<<bestAnswer.childeIndex<<"<< is :\n";
	for (int i = 0;i < bestAnswer.heightsOrder.size();i++) {
		cout << "A"<<i<<" = >>" << bestAnswer.heightsOrder[i] << "<<\n ";
	}
	system("pause");
	system("cls");
}

void printFullOrders() {
	system("cls");
	cout << "the full heights orders are :\n";
	for (int i = 0;i < fullResult.size();i++) {
		cout << "child " << i << " with "<<fullResult[i].paradox<<" paradox :\n";
		for (int j = 0;j < fullResult[i].heightsOrder.size();j++) {
			cout << "A" << j << " = >>" << fullResult[i].heightsOrder[j] << "<<\n ";
		}
		cout << "\n\n";
	}
	system("pause");
	system("cls");
}

void printAllParadox() {
	system("cls");
	cout << "the paradox for each childe  :\n";
	for (int i = 0;i < fullResult.size();i++) {
		cout << "child (" << i << ") with ->>" << fullResult[i].paradox << "<<- paradox \n";
		cout << "\n";
	}
	system("pause");
	system("cls");

}