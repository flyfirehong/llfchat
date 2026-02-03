#ifndef SINGLETON_H
#define SINGLETON_H
#include "global.h"

template <typename T>
class SingleTon{
protected:
    SingleTon() = default;
    SingleTon(const SingleTon<T>&) = default;
    SingleTon& operator = (const SingleTon<T>& st) = default;//禁用默认构造、拷贝构造以及拷贝赋值
    static std::shared_ptr<T> instance_;//引用计数为0时自动释放，解决了谁来销毁的问题，同时也避免了重复销毁的问题
public:
    static std::shared_ptr<T> GetInstance(){
        static std::once_flag s_flag;//第一次初始化的flag是false，调一次callonce会置为true，这样保证只初始化一次
        //也不会存在竞争问题，onceflag会做保证
        std::call_once(s_flag,[&](){
            instance_ = std::shared_ptr<T>(new T);
        });
        return instance_;
    }

    void PrintAddress(){
        std::cout<<instance_.get()<<std::endl;
    }

    ~SingleTon(){
        std::cout<<"this is singleton destruct"<<std::endl;
    }
};

//类内声明，类外初始化
template <typename T>
std::shared_ptr<T> SingleTon<T>::instance_ = nullptr;

#endif // SINGLETON_H
