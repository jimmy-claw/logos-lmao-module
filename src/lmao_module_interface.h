#ifndef LMAO_MODULE_INTERFACE_H
#define LMAO_MODULE_INTERFACE_H

#include <QObject>
#include <QString>
#include <QVariantList>
#include "interface.h"

/**
 * Interface for the LmaoModule — discover and communicate with A2A agents over Waku.
 */
class LmaoModuleInterface : public PluginInterface
{
public:
    virtual ~LmaoModuleInterface() = default;

    /**
     * Discover A2A agents on the Waku network.
     * @param timeoutMs  Discovery timeout in milliseconds (as string)
     * @return JSON { "success": true, "agents": [...] }
     */
    Q_INVOKABLE virtual QString discoverAgents(const QString& timeoutMs) = 0;

    /**
     * Send a text task to another agent.
     * @param agentPubkey  Target agent's public key
     * @param taskText     Task text content
     * @return JSON { "success": true, "task_id": "..." }
     */
    Q_INVOKABLE virtual QString sendTask(const QString& agentPubkey, const QString& taskText) = 0;

    /**
     * Get this agent's card as JSON.
     * @return JSON { "success": true, "card": { ... } }
     */
    Q_INVOKABLE virtual QString getAgentCard() = 0;
};

#define LmaoModuleInterface_iid "org.logos.LmaoModuleInterface"
Q_DECLARE_INTERFACE(LmaoModuleInterface, LmaoModuleInterface_iid)

#endif // LMAO_MODULE_INTERFACE_H
