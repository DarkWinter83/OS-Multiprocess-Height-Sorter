#include<iostream>
#include<fstream>
#include<vector>
#include<random>
#include<Windows.h>
#include<string>

using namespace std;

struct condition {
    int first;
    int middle;
    int last;
};

struct parentData {
	int numNames = 0;
	int numConditions = 0;
	int logicalProcess = 0;
	bool timerFlag = 0; 
	vector<float> heights;
	vector<condition> conditions;
};

struct bestOrder {
	int paradox = 0;
	vector<float> heightsOrder;
};

void readHeights(parentData&);
void readConditions(parentData&);
void readInfo(parentData&);
void readParentData(parentData&);
void writeResult(int, bestOrder,parentData);
vector<float> shuffleHeightsSorting(parentData data);

random_device ran;
mt19937 gen(ran());
int randMaker(int);

vector<int> INDEX;
bool checkUsedIndex(int);
bool findInVector(int);

int main(int argc, char* argv[]) {


	if (argc < 2) {
		cout << "Child received no index!" << endl;
		return -1;
	}

	int childeInedex = atoi(argv[1]);
	parentData PD;
	TCHAR NameInfo[] = TEXT("OSpInfo");
	HANDLE info = OpenFileMapping(FILE_MAP_ALL_ACCESS, false, NameInfo);

	if (!info) {
		exit(-1);
	}

	volatile int* bufInfo = (volatile int*)MapViewOfFile(info, FILE_MAP_READ, 0, 0, 4 * sizeof(int));
	if (!bufInfo) {
		cout << "we have a problem when trying open memory(INFO)....";
		CloseHandle(info);
		exit(-1);
	}
	PD.numNames = bufInfo[0];
	PD.numConditions = bufInfo[1];
	PD.logicalProcess = bufInfo[2];
	PD.timerFlag = bufInfo[3];


	readParentData(PD);
	
	vector<float>shuffledHeights;

	bestOrder answer;

	answer.paradox = PD.numConditions+1;

	while (PD.timerFlag)
	{
		int paradox = 0;
		shuffledHeights = shuffleHeightsSorting(PD);

		for (int i = 0;i < PD.numConditions;i++)
		{
			float HF = shuffledHeights[PD.conditions[i].first];
			float HM = shuffledHeights[PD.conditions[i].middle];
			float HL = shuffledHeights[PD.conditions[i].last];

			bool isOk = (HF < HM && HM < HL) || (HL < HM && HM < HF);

			if (!isOk) {
				paradox++;
			}
		}
		if (paradox < answer.paradox) {
			answer.paradox = paradox;
			answer.heightsOrder = shuffledHeights;
		}
		if(answer.paradox==0){
			break;
		}
		PD.timerFlag = bufInfo[3];
	}

	writeResult(childeInedex, answer, PD);

    return 0;


}

void readHeights(parentData& data)
{

	TCHAR NameHeights[] = TEXT("OSpHeights");
	HANDLE heights = OpenFileMapping(FILE_MAP_ALL_ACCESS, false, NameHeights);

	if (!heights) {
		exit(-1);
	}

	float* bufHeights = (float*)MapViewOfFile(heights, FILE_MAP_ALL_ACCESS, 0, 0, data.numNames * sizeof(float));
	if (!bufHeights) {
		cout << "we have a problem when trying open memory(height)....";
		CloseHandle(heights);
		exit(-1);
	}
	
	for (int i = 0;i < data.numNames;i++) {
		data.heights.push_back(bufHeights[i]);
	}

	UnmapViewOfFile(bufHeights);
	CloseHandle(heights);
}

void readConditions(parentData& data)
{
	TCHAR NameConditions[] = TEXT("OSpCond");
	HANDLE Conditions = OpenFileMapping(FILE_MAP_ALL_ACCESS, false, NameConditions);

	if (!Conditions) {
		exit(-1);
	}

	int* bufConditions = (int*)MapViewOfFile(Conditions, FILE_MAP_ALL_ACCESS, 0, 0, 3*data.numConditions * sizeof(int));
	if (!bufConditions) {
		cout << "we have a problem when trying open memory(Conditions)....";
		CloseHandle(Conditions);
		exit(-1);
	}

	for (int i = 0;i+2 < (data.numConditions*3);i+=3) {
		condition item;
		item.first = bufConditions[i];
		item.middle = bufConditions[i + 1];
		item.last = bufConditions[i + 2];

		data.conditions.push_back(item);
	}

	UnmapViewOfFile(bufConditions);
	CloseHandle(Conditions);

}

void readParentData(parentData& data)
{
	readHeights(data);
	readConditions(data);
}

void writeResult(int childeIndex, bestOrder answer,parentData data)
{
	TCHAR NameResualt[] = TEXT("OSpRes");
	HANDLE resualt = OpenFileMapping(FILE_MAP_ALL_ACCESS, false, NameResualt);

	if (!resualt) {
		exit(-1);
	}

	float* bufResualt = (float*)MapViewOfFile(resualt, FILE_MAP_ALL_ACCESS, 0, 0, data.logicalProcess * ((data.numNames) + 1) * sizeof(float));
	if (!bufResualt) {
		cout << "we have a problem when trying open memory(resualt)....";
		CloseHandle(resualt);
		exit(-1);
	}
	bufResualt[(childeIndex * (data.numNames + 1))] = answer.paradox;
	for (int i = 1;i < data.numNames+1;i++) {
		bufResualt[(childeIndex * (data.numNames + 1))+i] = answer.heightsOrder[i-1];

	}
	UnmapViewOfFile(bufResualt);
	CloseHandle(resualt);
}


vector<float> shuffleHeightsSorting(parentData data)
{
	int index = 0;
	vector<float>shuffledData;
	for (int i = 0;i < data.numNames;i++) {
		do {
			index = randMaker(data.numNames);

		} while (checkUsedIndex(index));
		shuffledData.push_back(data.heights[index]);
	}
	INDEX.clear();
	return shuffledData;
}

int randMaker(int max) {

	uniform_int_distribution<int> dist(0, max - 1);
	int randNum = dist(gen);
	return randNum;
}

bool checkUsedIndex(int index)
{
	if (findInVector(index)) {
		return true;
	}
	else {
		INDEX.push_back(index);
		return false;
	}

}

bool findInVector(int index)
{
	for (int i = 0;i < INDEX.size();i++) {
		if (INDEX[i] == index) {
			return true;
		}
	}
	return false;
}
