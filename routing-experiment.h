#include "ns3/aodv-module.h"
#include "ns3/applications-module.h"
#include "ns3/core-module.h"
#include "ns3/dsdv-module.h"
#include "ns3/dsr-module.h"
#include "ns3/flow-monitor-module.h"
#include "ns3/internet-module.h"
#include "ns3/mobility-module.h"
#include "ns3/network-module.h"
#include "ns3/olsr-module.h"
#include "ns3/yans-wifi-helper.h"

#include <fstream>
#include <iostream>

using namespace ns3;
using namespace dsr;

NS_LOG_COMPONENT_DEFINE("manet-routing-compare");

/**
 * Routing experiment class.
 *
 * It handles the creation and run of an experiment.
 */
class RoutingExperiment
{
  public:
    RoutingExperiment();
    /**
     * Run the experiment.
     */
    void Run();

    /**
     * Handles the command-line parameters.
     * @param argc The argument count.
     * @param argv The argument vector.
     */
    void CommandSetup(int argc, char** argv);

  private:
    /**
     * Setup the receiving socket in a Sink Node.
     * @param addr The address of the node.
     * @param node The node pointer.
     * @return the socket.
     */
    Ptr<Socket> SetupPacketReceive(Ipv4Address addr, Ptr<Node> node);
    /**
     * Receive a packet.
     * @param socket The receiving socket.
     */
    void ReceivePacket(Ptr<Socket> socket);
    /**
     * Compute the throughput.
     */
    void CheckThroughput();

    uint32_t port{9};            //receiving port number.
    uint32_t bytesTotal{0};      //total received bytes.
    uint32_t packetsReceived{0}; //total received packets.

    std::string m_CSVfileName{"scratch/manet-routing.output.csv"}; // CSV filename.
    int m_nSinks{10};                                      //number of sink nodes.
    std::string m_protocolName{"AODV"};                    //protocol name.
    double m_txp{7.5};                                     //tx power.
    bool m_traceMobility{true};                            //enable mobility tracing.
    bool m_flowMonitor{false};                             //enable flow monitor.
};

RoutingExperiment::RoutingExperiment()
{
}

static inline std::string
PrintReceivedPacket(Ptr<Socket> socket, Ptr<Packet> packet, Address senderAddress)
{
    std::ostringstream oss;

    oss << Simulator::Now().GetSeconds() << " " << socket->GetNode()->GetId();

    if (InetSocketAddress::IsMatchingType(senderAddress))
    {
        InetSocketAddress addr = InetSocketAddress::ConvertFrom(senderAddress);
        oss << " received one packet from " << addr.GetIpv4();
    }
    else
    {
        oss << " received one packet!";
    }
    return oss.str();
}

void
RoutingExperiment::ReceivePacket(Ptr<Socket> socket)
{
    Ptr<Packet> packet;
    Address senderAddress;
    while ((packet = socket->RecvFrom(senderAddress)))
    {
        bytesTotal += packet->GetSize();
        packetsReceived += 1;
        NS_LOG_UNCOND(PrintReceivedPacket(socket, packet, senderAddress));
    }
}

void
RoutingExperiment::CheckThroughput()
{
    double kbs = (bytesTotal * 8.0) / 1000;
    bytesTotal = 0;

    std::ofstream out(m_CSVfileName, std::ios::app);

    out << (Simulator::Now()).GetSeconds() << "," << kbs << "," << packetsReceived << ","
        << m_nSinks << "," << m_protocolName << "," << m_txp << "" << std::endl;

    out.close();
    packetsReceived = 0;
    Simulator::Schedule(Seconds(1), &RoutingExperiment::CheckThroughput, this);
}

Ptr<Socket>
RoutingExperiment::SetupPacketReceive(Ipv4Address addr, Ptr<Node> node)
{
    TypeId tid = TypeId::LookupByName("ns3::UdpSocketFactory");
    Ptr<Socket> sink = Socket::CreateSocket(node, tid);
    InetSocketAddress local = InetSocketAddress(addr, port);
    sink->Bind(local);
    sink->SetRecvCallback(MakeCallback(&RoutingExperiment::ReceivePacket, this));

    return sink;
}

void
RoutingExperiment::CommandSetup(int argc, char** argv)
{
    CommandLine cmd(__FILE__);
    cmd.AddValue("CSVfileName", "The name of the CSV output file name", m_CSVfileName);
    cmd.AddValue("traceMobility", "Enable mobility tracing", m_traceMobility);
    cmd.AddValue("protocol", "Routing protocol (OLSR, AODV, DSDV, DSR)", m_protocolName);
    cmd.AddValue("flowMonitor", "enable FlowMonitor", m_flowMonitor);
    cmd.Parse(argc, argv);

    std::vector<std::string> allowedProtocols{"OLSR", "AODV", "DSDV", "DSR"};

    //outputting current simulation parameters
    std::cout << std::endl << "Variable simulation parameters:" << std::endl << std::endl;
    std::cout << "Routing protocol: " << m_protocolName << std::endl;
    //mobility model parameters
    //disruption levels
    std::cout << "Number of sinks: " << m_nSinks << std::endl;
    std::cout << "Transmission power: " << m_txp << std::endl;
    std::cout << "Number of nodes: 50" << std::endl << std::endl;
    std::cout << "Static simulation parameters:" << std::endl << std::endl;
    std::cout << "Node speed: 20 m/s" << std::endl;
    std::cout << "Total simulation time: 200 seconds" << std::endl;
    std::cout << "Application data rate: 2048 bps" << std::endl;
    std::cout << "Application packet size: 64 bytes" << std::endl;
    std::cout << "Application start time: random between 100 and 101 seconds" << std::endl;
    std::cout << "Application stop time: 200 seconds" << std::endl;
    std::cout << "Application type: UDP" << std::endl;
    std::cout << "Application packet frequency: 4 packets per second" << std::endl;
    std::cout << "Application packet size: 64 bytes" << std::endl;
    std::cout << "Application data rate: 2048 bps" << std::endl << std::endl;
    std::cout << "Output files:" << std::endl << std::endl;
    std::cout << "CSV file name: " << m_CSVfileName << std::endl;
    std::cout << "Mobility tracing: " << (m_traceMobility ? "enabled" : "disabled") << std::endl;
    std::cout << "FlowMonitor: " << (m_flowMonitor ? "enabled" : "disabled") << std::endl;
    std::cout << "If these parameters are incorrect, cancel simulation and reconfigure" << std::endl;

    if (std::find(std::begin(allowedProtocols), std::end(allowedProtocols), m_protocolName) ==
        std::end(allowedProtocols))
    {
        NS_FATAL_ERROR("No such protocol:" << m_protocolName);
    }
}