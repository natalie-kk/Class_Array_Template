#pragma once

/*код шаблона функции следует помещать в заголовочном файле(*.h).То же относится и к шаблонам
классов.Весь код шаблона класса(и объявление класса, и реализацию его методов) рекомендуется помещать в
одном заголовочном файле.*/
#include<iostream>

using namespace std;

template<class T > ///////або template<typename T > різниці немає
class Array
{
	T* array = nullptr;   /////  Point* mas,  Person* mas, int* mas ......
	int size;/////кількість елементів в масиві з запасом

	///////int capacity;/////  реальний розмір динам масиву
public:
	/* 1)  ДЗ  !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
	*
	*
	* НЕ КОРИСТУЄМОСЬ КЛАСОМ string  , char* строки  або ваш власний клас My_string*/
	Array();
	Array(int size);
	Array(const Array& array);// copy construct
	Array(Array&& array);//move construct

	~Array();

	Array& operator=(const Array& obj);//operator=
	Array& operator=(Array&& obj);

	void Output()const;

	template <typename T>
	friend ostream& operator<<(ostream& os, const Array<T>& obj);
	template <typename T>
	friend istream& operator>>(istream& is, Array<T>& obj);

	void AddLast(const T& value);
	void DellLast();
	void AddIndex(T num, int index);
	void DellIndex(int index);

	T& operator[](int index);
	int GetSize()const/////  inline
	{
		return size;
	}

	const T* GetPtr()const; 

	void SetSize(int s);

	void SetPtr(T*& ptr, int& size)///move
	{
		delete[] array;
		array = ptr;
		ptr = nullptr;
		this->size = size;
		size = 0;
	}
};


template<class T>  Array<T>::Array()
{
	size = 10;
	array = new T[size];          //mas = new Student[10];    =>   должен быть конструктор по умолчанию
	for (int i = 0; i < size; i++)
	{
		array[i] = -30 + rand() % 100 * 1.2;   ////в типі T  operator = (double d)
	}
}

template<typename T>
inline Array<T>::Array(int size)
{
	this->size = size;
	array = new T[this->size];
	for (int i = 0; i < this->size; i++)
		array[i] = -50 + rand() % 61 * 1.2;
}

template<class T> void Array<T>::Output()const
{
	for (int i = 0; i < size; i++)
	{
		cout << array[i] << "\t";  //// int  cout<<int  ////    Product    cout<<Product   треба перегрузити оператор виводу  для Product    ШАБЛОН вимагає перегрузку
	}
	cout << endl << endl;
}

template<class T>
inline void Array<T>::AddLast(const T& value)
{
	T* temp = new T [size + 1];
	for (int i = 0; i < size; i++)
		temp[i] = array[i];
	temp[size] = value;
	delete[]array;
	array = temp;
	size++;
}

template<class T>
inline void Array<T>::DellLast()
{
	if (size == 0) 
		return;
	if (size == 1) { 
		delete[] array; 
		array = nullptr; 
		size = 0; 
		return; }

	T* temp = new T[size - 1];
	int count = 0;
	for (int i = 0; i < size - 1; i++) {
		temp[i] = array[i];
	}
	size--;
	delete[] array;
	array = temp;
}

template<class T>
inline void Array<T>::AddIndex(T num, int index)
{
	if (index < 0) index = 0;
	if (index > size) index = size;
	int j = 0;
	T* temp = new T[size + 1];
	for (int i = 0; i < size; i++) {
		if (i == index)
			temp[j++] = num;
		temp[j++] = array[i];
	}
	delete[]array;
	array = temp;
	size++;
}

template<class T>
inline void Array<T>::DellIndex(int index)
{
	if (size == 1) {
		delete[] array;
		array = nullptr;
		size = 0;
		return;
	}
	T* temp = new T[size - 1];
	int count = 0;
	for (int i = 0; i < size; i++) {
		if (i == index)
			count = 1;
		temp[i] = array[i + count];
	}
	size--;
	delete[] array;
	array = temp;
}



template<class T>Array<T>::~Array()
{
	if (array != nullptr)
	{
		delete[] array;
	}
}

template<class T>
inline T& Array<T>::operator[](int index)
{
	return array[index];
}

template<class T>
inline const T* Array<T>::GetPtr() const
{
	return array;
}

template<class T>
inline void Array<T>::SetSize(int s)
{
	if (s > size)
	{
		T* temp = new T[s]{};
		for (int i = 0; i < size; i++)
			temp[i] = array[i];
		size = s;
		delete[] array;
		array = temp;
	}
	else
	{
		T* temp = new T[s]{};
		for (int i = 0; i < s; i++)
			temp[i] = array[i];
		size = s;
		delete[] array;
		array = temp;
	}
}

template<typename T>
inline Array<T>::Array(const Array& arr)
{
	size = arr.size;
	array = new T[size];
	for (int i = 0; i < size; i++)
		array[i] = arr.array[i];
}

template<typename T>
inline Array<T>::Array(Array&& arr)
{
	array = arr.array;
	size = arr.size;

	arr.array = nullptr;
	arr.size = 0;
}


template<typename T>
inline Array<T>& Array<T>::operator=(const Array<T>& obj)
{
	if (this == &obj)
		return *this;
	delete[]array;
	size = obj.size;
	array = new T[size];
	for (int i = 0; i < size; i++)
		array[i] = obj.array[i];
	return *this;
}

template<typename T>
inline Array<T>& Array<T>::operator=(Array<T>&& obj)
{
	if (this == &obj)
		return *this;
	delete[]array;
	array = obj.array;
	size = obj.size;

	obj.array = nullptr;
	obj.size = 0;
	return *this;
}

template<typename T>
ostream& operator<<(ostream& os, const Array<T>& obj)
{
	for (int i = 0; i < obj.size; i++)
		os << obj.array[i] << " ";
	os << endl;
	return os;
}

template<typename T>
istream& operator>>(istream& is, Array<T>& obj)
{
	cout << "Input arrays size: ";
	unsigned int n;
	is >> n;

	delete[] obj.array;
	obj.size = n;
	obj.array = (obj.size ? new T[obj.size] : nullptr);

	for (unsigned int i = 0; i < obj.size; i++) {
		cout << "Input #" << i << ": ";
		is >> obj.array[i];
	}
	return is;
}