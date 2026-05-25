#include<iostream>
#include<string>
//简单创建了一个String类并使用深拷贝构造函数实现了深拷贝
class String
{
private:
	char* m_Buffer;
	unsigned int m_Size;
public:
	String(const char* string)
	{
		m_Size = strlen(string);
		m_Buffer = new char[m_Size+1];
		memcpy(m_Buffer,string, m_Size);
		m_Buffer[m_Size] = 0;
	}
	String(const String& other) : m_Size(other.m_Size)     //深拷贝构造函数。基础数值类型直接浅拷贝就行，只有堆内存指针才必须深拷贝
	{
		m_Buffer = new char[m_Size + 1];
		memcpy(m_Buffer, other.m_Buffer, m_Size + 1);
	}
	friend std::ostream& operator<<(std::ostream& stream, const String& string);
	~String()
	{
		delete[] m_Buffer;
	}
	char& operator[](unsigned int index)  //操作符[]重载
	{
		return m_Buffer[index];
	}
	
};
void PrintString(const String& string)  //写在类外，传参
{
	std::cout << string << std::endl;
}
std::ostream& operator<<(std::ostream& stream, const String& string)
{
	stream << string.m_Buffer;
	return stream;
}
int main()
{
	String s1 = "weide";
	String s2 = s1;      //左右两边都是对象并且s2新创建所以调用拷贝构造函数
	s2[2] = 'a';
	PrintString(s1);
	PrintString(s2);

	std::cin.get();

}