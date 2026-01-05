class IPlugin {
public:
    virtual ~IPlugin() = default;
    virtual string Excute() = 0;
    virtual int GetID() = 0;
    virtual void Help() = 0;
};