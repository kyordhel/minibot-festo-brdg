#include "hal.h"
#include <cstdio>
#include <cstring>

using namespace minibot;

/* ** *****************************************************************
*
* Helper prototypes
*
** ** ****************************************************************/
// void heapsort(std::shared_ptr<avtuple_t[]> arr, int16_t n);
// void max_heapify(std::shared_ptr<avtuple_t[]> arr, int16_t heap_size, int16_t i);
// template<typename T>
// static inline void swap(std::shared_ptr<T[]> arr, int16_t i, int16_t j);

void heapsort(std::vector<avtuple_t> arr, int16_t n);
void max_heapify(std::vector<avtuple_t> arr, int16_t heap_size, int16_t i);
template<typename T>
static inline void swap(std::vector<T> arr, int16_t i, int16_t j);


/* ** *****************************************************************
*
* BatterySenRead Method definitions
*
** ** ****************************************************************/
BatterySenRead::BatterySenRead():
	reading( (sbatteryr_t){-1, -1} ){}

BatterySenRead::BatterySenRead(const sbatteryr_t& rdng):
	reading( (sbatteryr_t){rdng.voltage, rdng.percentage} ){}

float  BatterySenRead::getVoltage(){
	return reading.voltage;
}

int8_t  BatterySenRead::getPercentage(){
	return reading.percentage;
}

BatterySenRead::operator const sbatteryr_t() const{
	return reading;
}

BatterySenReadPtr BatterySenRead::fromPayload(const std::vector<char>& payload, size_t offset){
	size_t data_size = sizeof(sbatteryr_t);
	if( (offset + data_size) < payload.size() ) return nullptr;

	BatterySenReadPtr senPtr = std::make_shared<BatterySenRead>();
	void* data_ptr = (char*)&(senPtr->reading);
	std::memcpy(data_ptr, payload.data()+offset, data_size);
	return senPtr;
}


/* ** *****************************************************************
*
* FloorSenRead Method definitions
*
** ** ****************************************************************/
FloorSenRead::FloorSenRead():
	readings((sfloorr_t){-1,-1,-1,-1}){}

FloorSenRead::FloorSenRead(const float data[4]):
	readings((sfloorr_t){data[0],data[1],data[2],data[3]}){}

FloorSenRead::FloorSenRead(const sfloorr_t& data):
	readings(data){}

float& FloorSenRead::operator [](int ix) {
	return readings.data[ix];
}

float FloorSenRead::operator [](int ix) const {
	return readings.data[ix];
}

FloorSenRead::operator const sfloorr_t() const {
	return readings;
}

FloorSenReadPtr FloorSenRead::fromPayload(const std::vector<char>& payload, size_t offset){
	size_t data_size = sizeof(sfloorr_t);
	if( (offset + data_size) < payload.size() ) return nullptr;

	FloorSenReadPtr senPtr = std::make_shared<FloorSenRead>();
	void* data_ptr = (char*)&(senPtr->readings);
	std::memcpy(data_ptr, payload.data()+offset, data_size);
	return senPtr;
}

/* ** *****************************************************************
*
* LightSenRead Method definitions
*
** ** ****************************************************************/

LightSenRead::LightSenRead():
	readings{-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,}{}

LightSenRead::LightSenRead(const slightr_t data):
	readings(data){}

LightSenRead::LightSenRead(const std::vector<avtuple_t>& data):
	readings{-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,}{
		uint8_t ds = ( data.size() <= 8 ) ? data.size() : 8;
		for( uint8_t i = 0; i < 8; ++i) readings.data[i] = data[i];
}

avtuple_t& LightSenRead::operator [](int ix) {
	return readings.data[ix];
}

avtuple_t LightSenRead::operator [](int ix) const {
	return readings.data[ix];
}

LightSenRead::operator const slightr_t() const {
	return readings;
}

LightSenRead::operator std::vector<avtuple_t>() const {
	return std::vector<avtuple_t>({
		readings.data[0], readings.data[1], readings.data[2], readings.data[3],
		readings.data[4], readings.data[5], readings.data[6], readings.data[7]
	});
}

LightSenReadPtr LightSenRead::fromPayload(const std::vector<char>& payload, size_t offset){
	size_t data_size = sizeof(slightr_t);
	if( (offset + data_size) < payload.size() ) return nullptr;

	LightSenReadPtr senPtr = std::make_shared<LightSenRead>();
	void* data_ptr = (char*)&(senPtr->readings);
	std::memcpy(data_ptr, payload.data()+offset, data_size);
	return senPtr;
}

/* ** *****************************************************************
*
* DistSenRead Method definitions
*
** ** ****************************************************************/
DistSenRead::DistSenRead(uint16_t num_readings): nr(num_readings),
	readings(nr)
{
	for(uint16_t i = 0; i < nr; ++i)
		readings[i] = (avtuple_t){-1.0f, -1.0f};
}

DistSenRead::DistSenRead(const avtuple_t* data, uint16_t nr): nr(nr),
	readings(nr)
{
	for(uint16_t i = 0; i < nr; ++i)
		readings[i] = (avtuple_t){data[i].angle, data[i].value};
}

DistSenRead::DistSenRead(const std::vector<avtuple_t>& data):
	readings( data.size() ){
		for( uint8_t i = 0; i < data.size(); ++i)
			readings[i] = data[i];
}

uint16_t DistSenRead::getNumReadings(){
	return nr;
}

// std::shared_ptr<float[]> DistSenRead::getAngles(){
// 	auto angles = std::shared_ptr<float[]>(new float[nr]);
// 	for(uint16_t i = 0; i < nr; ++i) angles[i] = readings[i].angle;
// 	return angles;
// }

std::vector<float> DistSenRead::getAngles(){
	std::vector<float> angles = std::vector<float>(nr);
	for(uint16_t i = 0; i < nr; ++i) angles[i] = readings[i].angle;
	return angles;
}

// std::shared_ptr<float[]> DistSenRead::getDistances(){
// 	auto distances = std::shared_ptr<float[]>(new float[nr]);
// 	for(uint16_t i = 0; i < nr; ++i) distances[i] = readings[i].value;
// 	return distances;
// }

std::vector<float> DistSenRead::getDistances(){
	std::vector<float> distances = std::vector<float>(nr);
	for(uint16_t i = 0; i < nr; ++i) distances[i] = readings[i].value;
	return distances;
}

bool DistSenRead::getReading(uint8_t ix, float& sa, float& sv){
	sa = sv = -1;
	if(ix >= nr) return false;
	sa = readings[ix].angle;
	sv = readings[ix].value;
	return (sa != -1) && (sv != -1);
}

void DistSenRead::sort(){
	// 1. Replace negative angles with an arbitrarilly big value
	for(int16_t i = 0; i < nr; ++i)
		if(readings[i].angle < 0) readings[i].angle = 3e38f;
	// 2. [Heap] sort the arrays
	heapsort(readings, nr);

	// 3. Restore replaced values. Crop array to the first negative
	for(int16_t i = nr-1; i >= 0; --i){
		if(readings[i].angle <= 1.0f) break;
		readings[i].angle = -1.0f;
		nr = i;
	}
}

avtuple_t& DistSenRead::operator [](int ix) {
	return readings[ix];
}

avtuple_t DistSenRead::operator [](int ix) const {
	return readings[ix];
}

DistSenRead::operator const avtuple_t*() const {
	return readings.data();
}

DistSenRead::operator std::vector<avtuple_t>() const {
	return readings;
}

DistSenReadPtr DistSenRead::fromPayload(const std::vector<char>& payload, size_t offset){
	if( (offset + 2) < payload.size() ) return nullptr;

	uint16_t nr;
	std::memcpy(&nr, payload.data() + offset, +2);
	size_t data_size = nr * sizeof(avtuple_t);
	offset+=2;
	if( (offset + data_size) < payload.size() ) return nullptr;

	DistSenReadPtr senPtr= std::make_shared<DistSenRead>(nr);
	void* data_ptr = (char*)&(senPtr->readings);
	std::memcpy(data_ptr, payload.data()+offset, data_size);
	senPtr->sort();
	return senPtr;
}

/* ** *****************************************************************
*
* Helper function definitions
*
** ** ****************************************************************/
template<typename T>
static inline
void swap(std::vector<T> arr, int16_t i, int16_t j){
	T tmp = arr[i];
	arr[i] = arr[j];
	arr[j] = tmp;
}

void max_heapify(std::vector<avtuple_t> array, int16_t heap_size, int16_t i) {
	int16_t largest;
	int16_t l = 2*i + 1;
	int16_t r = 2*i + 2;

	if ( (l < heap_size) && (array[l].angle > array[i].angle) )
		largest = l;
	else largest = i;
	if ( (r < heap_size) && (array[r].angle > array[largest].angle) )
		largest = r;
	if( largest != i ){
		swap(array, i, largest);
		max_heapify(array, heap_size, largest);
	}
}


void heapsort(std::vector<avtuple_t> array, int16_t n) {
	int16_t i;
	for (i = n / 2 - 1; i >= 0; --i) // Build max heap
		max_heapify(array, n, i);
	for (int i = n - 1; i > 0; --i) {
		swap(array, 0, i);
		max_heapify(array, i, 0);
    }
}

/*
void max_heapify(std::shared_ptr<float[]> keys, std::shared_ptr<float[]> vals, int8_t heap_size, int8_t i) {
	int8_t largest;
	int8_t l = 2*i + 1;
	int8_t r = 2*i + 2;

	if ( (l < heap_size) && (keys[l] > keys[i]) )
		largest = l;
	else largest = i;
	if ( (r < heap_size) && (keys[r] > keys[largest]) )
		largest = r;
	if( largest != i ){
		swap(keys, i, largest);
		swap(vals, i, largest);
		max_heapify(keys, vals, heap_size, largest);
	}
}


void heapsort(std::shared_ptr<float[]> keys, std::shared_ptr<float[]> vals, int8_t n) {
	int8_t i;
	for (i = n / 2 - 1; i >= 0; --i) // Build max heap
		max_heapify(keys, vals, n, i);
	for (int i = n - 1; i > 0; --i) {
		swap(keys, 0, i);
		swap(vals, 0, i);
		max_heapify(keys, vals, i, 0);
    }
}
*/
