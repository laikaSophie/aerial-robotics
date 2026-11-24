#include <chrono>
#include <memory>
#include <string>

#include <gz/plugin/Register.hh>
#include <gz/transport/Node.hh>
#include <gz/msgs/vector3d.pb.h>

#include <gz/sim/System.hh>
#include <gz/sim/EntityComponentManager.hh>

#include <gz/sim/components/Wind.hh>
#include <gz/sim/components/LinearVelocity.hh>
#include <gz/sim/components/Name.hh>

namespace wind_viz
{

class WindVelocityPublisher :
    public gz::sim::System,
    public gz::sim::ISystemConfigure,
    public gz::sim::ISystemPostUpdate
{
  public: void Configure(
      const gz::sim::Entity &_entity,
      const std::shared_ptr<const sdf::Element> &,
      gz::sim::EntityComponentManager &_ecm,
      gz::sim::EventManager &) override
  {
    auto worldName =
        _ecm.Component<gz::sim::components::Name>(_entity);

    if (!worldName)
    {
      gzerr << "[WindVelocityPublisher] No se encontro el nombre del mundo.\n";
      return;
    }

    this->topic =
        "/world/" + worldName->Data() + "/wind_velocity";

    this->publisher =
        this->node.Advertise<gz::msgs::Vector3d>(this->topic);

    if (!this->publisher)
    {
      gzerr << "[WindVelocityPublisher] No se pudo publicar en "
            << this->topic << "\n";
      return;
    }

    this->windEntity =
        _ecm.EntityByComponents(gz::sim::components::Wind());

    gzmsg << "[WindVelocityPublisher] Publicando viento instantaneo en "
          << this->topic << "\n";
  }

  public: void PostUpdate(
      const gz::sim::UpdateInfo &_info,
      const gz::sim::EntityComponentManager &_ecm) override
  {
    if (!this->publisher)
      return;

    // Si la entidad todavía no estaba disponible durante Configure,
    // intentamos localizarla nuevamente.
    if (this->windEntity == gz::sim::kNullEntity)
    {
      this->windEntity =
          _ecm.EntityByComponents(gz::sim::components::Wind());

      if (this->windEntity == gz::sim::kNullEntity)
        return;
    }

    const auto *windVelocity =
        _ecm.Component<gz::sim::components::WorldLinearVelocity>(
            this->windEntity);

    if (!windVelocity)
      return;

    // Publicar a 20 Hz de tiempo de simulacion.
    const double simTime =
        std::chrono::duration<double>(_info.simTime).count();

    if (this->lastPublishTime >= 0.0 &&
        simTime - this->lastPublishTime < 0.05)
      return;

    this->lastPublishTime = simTime;

    const auto &velocity = windVelocity->Data();

    gz::msgs::Vector3d message;
    message.set_x(velocity.X());
    message.set_y(velocity.Y());
    message.set_z(velocity.Z());

    this->publisher.Publish(message);
  }

  private: gz::transport::Node node;
  private: gz::transport::Node::Publisher publisher;
  private: gz::sim::Entity windEntity{gz::sim::kNullEntity};
  private: std::string topic;
  private: double lastPublishTime{-1.0};
};

}  // namespace wind_viz

GZ_ADD_PLUGIN(
    wind_viz::WindVelocityPublisher,
    gz::sim::System,
    wind_viz::WindVelocityPublisher::ISystemConfigure,
    wind_viz::WindVelocityPublisher::ISystemPostUpdate
)

GZ_ADD_PLUGIN_ALIAS(
    wind_viz::WindVelocityPublisher,
    "wind_viz::WindVelocityPublisher"
)
