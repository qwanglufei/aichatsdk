#pragma once

#include <string>
#include <ctime>

namespace ai_chat_sdk {
    // 消息配置信息
    struct Message {
        std::string id;             //消息的ID
        std::string _role;           //发送消息的角色，例如user、assistant、system等
        std::string _content;        //发送的消息内容
        std::time_t _create_time;    //消息创建时间
        Message(std::string role, std::string content) 
        : _role(role), _content(content), _create_time(std::time(nullptr)) 
        {}
    
    };
    //会话
    struct Session {
        std::string id;                                 //会话的ID
        std::string _model_name;                        //模型的名称
        std::vector<Message> _messages;                 //会话中的消息列表
        std::time_t _create_time;                       //会话创建时间
        std::time_t _update_time;                       //会话更新时间

        Session(const std::string& modelName) 
        : _model_name(modelName), _create_time(std::time(nullptr)), _update_time(std::time(nullptr)) 
        {}

    }
    //模型调用时的配置信息
    struct Config {
        std::string _model_name;                //模型的名称
        std::string _temperature = 0.7;         //温度参数，用于控制生成文本的随机性
        std::string _max_tokens = 2048;         //最大生成的token数 
        
        CommonConfig(std::string modelName) 
        : _model_name(modelName)             
        {}
    };

    //api云端大模型调用配置信息
    struct ApiConfig : public Config {
        std::string _apiKey;        //模型的API密钥
    };
    //使用ollama本地模型调用配置信息

    // LLM模型的描述信息
    struct ModelInfo {
        std::string _name;                  //模型的名称
        std::string _desc;                  //模型的描述
        std::string _developer;             //模型的开发者
        std::string _base_url;              //模型的API基础URL
        std::bool _is_invalid = false;      //模型是否无效
        
        ModelInfo(const std::string& modelName, const std::string& modelDesc = "", 
            const std::string& developer = "", const std::string& baseUrl = "") 
        : _name(modelName)
        , _desc(modelDesc)
        , _developer(developer)
        , _base_url(baseUrl)     
        {}
    };
 

   
    
   } // end namespace ai_chat_sdk
