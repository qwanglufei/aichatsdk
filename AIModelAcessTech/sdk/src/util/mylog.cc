#include "../../include/util/mylog.h"
#include <spdlog/async.h>
#include <spdlog/sinks/basic_file_sink.h>
#include <spdlog/sinks/stdout_color_sinks.h>
#include <spdlog/spdlog.h>

namespace mylog {
// 初始化静态成员变量
std::shared_ptr<spdlog::logger> logger::_logger;
std::mutex logger::_mutex;

logger::logger(){};
// 定义静态成员方法初始化日志实例
// 方法参数 ：日志器名称，日志输出路径，日志级别
// 方法返回值 ：void
void logger::init_logger(const std::string &logger_name,
                         const std::string &logfile,
                         spdlog::level::level_enum log_level)
    {
  if (nullptr == _logger)
  {
    // 创建互斥锁保证线程安全
    std::lock_guard<std::mutex> lock(_mutex);
    if (nullptr == _logger)
    {
      // 设置日志器的全局刷新策略
      // 当日志级别大于log_level时，输出日志
      spdlog::flush_on(log_level);
      // 初始化全局线程池
      // 日志队列大小，负责输出日志信息的线程数
      spdlog::init_thread_pool(32768, 1);
      // 创建异步日志器
      if ("stdout" == logfile)
      {
        // 创建标准输出日志器
        _logger = spdlog::stdout_color_mt<spdlog::async_factory>(logger_name);
      }
      else
      {
        // 创建文件日志器
        _logger = spdlog::basic_logger_mt<spdlog::async_factory>(logger_name,logfile);
      }
      // 设置日志输出格式
      _logger->set_pattern("[%H:%M:%S][%n][%-7l]%v");
      // 设置日志级别
      _logger->set_level(log_level);
    }
  }
  return;
}
std::shared_ptr<spdlog::logger> logger::get_logger() { return _logger; }

} // namespace mylog
