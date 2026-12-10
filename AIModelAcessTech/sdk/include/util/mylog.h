#pragma once
//包含头文件
#include <spdlog/spdlog.h>

//定义命名空间
namespace mylog {
// 封装单例模式
class logger 
{
public:
    //定义静态成员方法初始化日志实例
    //方法参数 ：日志器名称，日志输出路径，日志级别
    static void init_logger(const std::string& logger_name, const std::string& logfile, spdlog::level::level_enum log_level);
    //静态成员方法获取日志器对象
    static std::shared_ptr<spdlog::logger> get_logger();

    
private:
    //定义私有构造函数
    logger();
    //禁用拷贝和赋值运算符重载
    logger(const logger&) = delete;
    logger& operator=(const logger&) = delete;
private:
    static std::shared_ptr<spdlog::logger> _logger; // 静态成员保证全局唯一
    static std::mutex _mutex;

//使用宏封装spdlog的日志使用
#define DBG(fmt,...) mylog::logger::get_logger()->debug(std::string("[{}:{}]: ") + fmt,__FILE__, __LINE__,##__VA_ARGS__)
#define INFO(fmt,...) mylog::logger::get_logger()->info(std::string("[{}:{}]: ") + fmt,__FILE__, __LINE__,##__VA_ARGS__)
#define WARN(fmt,...) mylog::logger::get_logger()->warn(std::string("[{}:{}]: ") + fmt,__FILE__, __LINE__,##__VA_ARGS__)
#define ERR(fmt,...) mylog::logger::get_logger()->error(std::string("[{}:{}]: ") + fmt,__FILE__, __LINE__,##__VA_ARGS__)

};
} // end mylog