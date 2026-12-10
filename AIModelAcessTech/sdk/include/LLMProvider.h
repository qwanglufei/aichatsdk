#include <string>
#include <map>
#include <functional>
#include "common.h"
/*
 * @brief 大模型提供器接口
 * 抽象类
 * 用于定义大模型提供器的接口，子类需要实现具体的模型调用逻辑。
    成员方法：
    * initModel: 初始化大模型
    * isAvailable: 检测模型是否有效
    * getModelName: 获取模型名称
    * getModelDesc: 获取模型描述信息
    * sendMessage: 发送消息到大模型,默认模型应答方式为全量返回
    * sendMessageStream: 发送消息到大模型,增量返回，流式响应
    成员属性：
    * _is_available: 模型是否可用
    * _api_key: 模型的API密钥
    * _base_url: 模型的调用节点
*/
//定义命名空间
namespace ai_chat_sdk {
class LLMProvider
{
public:
    //初始化大模型
    //传入键值对，用于初始化大模型
    virtual void initModel(const std::map<std::string, std::string> &config) = 0;
    //检测模型是否有效
    virtual bool isAvailable() = 0;
    //获取模型名称
    virtual std::string getModelName() = 0;
    //获取模型描述信息
    virtual std::string getModelDesc() = 0;
    //发送消息到大模型,默认模型应答方式为全量返回
    //参数：
    // messages: 要发送的消息列表
    // requestParams: 模型调用时的配置信息
    virtual std::string sendMessage(const std::vector<Message> &messages, const std::map<std::string, std::string> &requestParams) = 0;
    //发送消息到大模型,增量返回，流式响应
    //参数：
    // messages: 要发送的消息列表
    // requestParams: 模型调用时的配置信息
    // callback：对模型的响应的处理函数 void(模型每次返回的字符, 是否是最后一个字符)
    virtual std::string sendMessageStream(const std::vector<Message> &messages, 
                                          const std::map<std::string, std::string> &requestParams,
                                          std::function<void(const std::string &, bool)> callback
                                        ) = 0;
protected:
    bool _is_available = false;         // 标记模型是否可用
    std::string _api_key;               // 模型的API密钥
    std::string _base_url;               // 模型的调用节点

};
}