#include "ns3/applications-module.h"
#include "ns3/core-module.h"
#include "ns3/internet-module.h"
#include "ns3/network-module.h"
#include "ns3/point-to-point-module.h"
#include "ns3/error-model.h"
#include <iostream>
using namespace ns3;
static uint64_t g_rx=0, g_retx=0, g_txSeg=0, g_drop=0, g_phyRx=0;
static double g_first=-1, g_last=-1;
static void OnRx(Ptr<const Packet> p, const Address&){
  g_rx+=p->GetSize(); double t=Simulator::Now().GetSeconds();
  if(g_first<0) g_first=t; g_last=t;
}
static void OnRetx(Ptr<const Packet>, const TcpHeader&, const Address&, const Address&, Ptr<const TcpSocketBase>){ g_retx++; }
static void OnTx(Ptr<const Packet> p, const TcpHeader&, Ptr<const TcpSocketBase>){ if(p->GetSize()>0) g_txSeg++; }
static void OnDrop(Ptr<const Packet>){ g_drop++; }
static void OnPhyRx(Ptr<const Packet>){ g_phyRx++; }
static void Hook(){
  Config::ConnectWithoutContext("/NodeList/0/$ns3::TcpL4Protocol/SocketList/0/Retransmission", MakeCallback(&OnRetx));
  Config::ConnectWithoutContext("/NodeList/0/$ns3::TcpL4Protocol/SocketList/0/Tx", MakeCallback(&OnTx));
}
int main(int argc,char*argv[]){
  std::string tcp="TcpCubic", bw="10Mbps"; double delayMs=0, loss=0, stop=600; uint32_t run=1; uint64_t fileBytes=5000000;
  CommandLine cmd; cmd.AddValue("tcp","TcpLinuxReno|TcpCubic|TcpNewReno",tcp); cmd.AddValue("delayMs","one-way delay ms",delayMs);
  cmd.AddValue("loss","packet loss prob (0-1)",loss); cmd.AddValue("run","run number",run); cmd.AddValue("bytes","file size",fileBytes);
  cmd.AddValue("bw","bandwidth",bw); cmd.AddValue("stop","max sim time s",stop); cmd.Parse(argc,argv);
  RngSeedManager::SetSeed(12345); RngSeedManager::SetRun(run);
  Config::SetDefault("ns3::TcpL4Protocol::SocketType", TypeIdValue(TypeId::LookupByName("ns3::"+tcp)));
  Config::SetDefault("ns3::TcpSocket::SegmentSize", UintegerValue(1448));
  Config::SetDefault("ns3::TcpSocket::SndBufSize", UintegerValue(4194304));
  Config::SetDefault("ns3::TcpSocket::RcvBufSize", UintegerValue(4194304));
  NodeContainer n; n.Create(2);
  PointToPointHelper p2p; p2p.SetDeviceAttribute("DataRate",StringValue(bw));
  p2p.SetChannelAttribute("Delay",TimeValue(MilliSeconds(delayMs)));
  NetDeviceContainer d=p2p.Install(n);
  if(loss>0){
    Ptr<RateErrorModel> em=CreateObject<RateErrorModel>();
    em->SetAttribute("ErrorUnit",StringValue("ERROR_UNIT_PACKET"));
    em->SetAttribute("ErrorRate",DoubleValue(loss));
    em->SetRandomVariable(CreateObject<UniformRandomVariable>());
    em->AssignStreams(100+run);
    d.Get(1)->SetAttribute("ReceiveErrorModel",PointerValue(em));
  }
  InternetStackHelper st; st.Install(n);
  Ipv4AddressHelper a; a.SetBase("10.1.1.0","255.255.255.0"); Ipv4InterfaceContainer i=a.Assign(d);
  uint16_t port=9;
  PacketSinkHelper sink("ns3::TcpSocketFactory",InetSocketAddress(Ipv4Address::GetAny(),port));
  ApplicationContainer sa=sink.Install(n.Get(1)); sa.Start(Seconds(0)); sa.Stop(Seconds(stop));
  BulkSendHelper bs("ns3::TcpSocketFactory",InetSocketAddress(i.GetAddress(1),port));
  bs.SetAttribute("MaxBytes",UintegerValue(fileBytes)); bs.SetAttribute("SendSize",UintegerValue(1448));
  ApplicationContainer ca=bs.Install(n.Get(0)); ca.Start(Seconds(1.0)); ca.Stop(Seconds(stop));
  sa.Get(0)->TraceConnectWithoutContext("Rx",MakeCallback(&OnRx));
  d.Get(1)->TraceConnectWithoutContext("PhyRxDrop",MakeCallback(&OnDrop));
  d.Get(1)->TraceConnectWithoutContext("PhyRxEnd",MakeCallback(&OnPhyRx));
  Simulator::Schedule(Seconds(1.0)+NanoSeconds(1),&Hook);
  // stop early once all bytes are received
  Simulator::Stop(Seconds(stop));
  Simulator::Run(); Simulator::Destroy();
  double dur=(g_rx>0)? g_last-1.0 : 0;
  std::cout.precision(9);
  std::cout<<"RESULT,"<<tcp<<","<<delayMs<<","<<loss<<","<<run<<","<<fileBytes<<","<<g_rx<<","<<dur<<","
   <<(g_rx==fileBytes?"COMPLETED":"INCOMPLETE")<<","<<g_retx<<","<<g_txSeg<<","<<g_drop<<","<<g_phyRx<<std::endl;
  return 0;
}
