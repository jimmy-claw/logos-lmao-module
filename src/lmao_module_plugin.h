#ifndef LMAO_MODULE_PLUGIN_H
#define LMAO_MODULE_PLUGIN_H

#include <QObject>
#include <QString>
#include "lmao_module_interface.h"

#ifdef __cplusplus
extern "C" {
#endif
#include "lmao_ffi.h"
#ifdef __cplusplus
}
#endif

class LogosAPI;
class AgentListModel;

/**
 * LmaoModulePlugin — Qt6 plugin wrapping the lmao-ffi C library
 * for A2A agent discovery and communication over Waku.
 */
class LmaoModulePlugin : public QObject, public LmaoModuleInterface
{
    Q_OBJECT
    Q_PLUGIN_METADATA(IID LmaoModuleInterface_iid FILE "metadata.json")
    Q_INTERFACES(LmaoModuleInterface PluginInterface)

public:
    explicit LmaoModulePlugin(QObject* parent = nullptr);
    ~LmaoModulePlugin() override;

    QString name() const override { return QStringLiteral("lmao_module"); }
    QString version() const override { return QStringLiteral("1.0.0"); }
    Q_INVOKABLE void initLogos(LogosAPI* api);

    Q_INVOKABLE QString discoverAgents(const QString& timeoutMs) override;
    Q_INVOKABLE QString sendTask(const QString& agentPubkey, const QString& taskText) override;
    Q_INVOKABLE QString getAgentCard() override;

signals:
    void eventResponse(const QString& eventName, const QVariantList& args);

private:
    LogosAPI* m_logosAPI = nullptr;
    AgentListModel* m_model = nullptr;

    static QString callFfiStr(char* raw);
};

#endif // LMAO_MODULE_PLUGIN_H
