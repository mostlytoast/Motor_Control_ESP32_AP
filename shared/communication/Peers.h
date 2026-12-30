#ifndef PEERS_H
#define PEERS_H
#include <Arduino.h>

#include <iostream>
#include <string>
#include <vector>

#include "../utils/MacUtils.h"
#include "Peer.h"

class Peers {
 public:
  friend std::ostream& operator<<(std::ostream& os, const Peers& p);

  int getNumberOfPeers();

  // Peer* findPeer(int index_);

  Peer* findPeer(const uint8_t* mac_);

  Peer* addPeer(Peer* peer_);

  void removePeer(const uint8_t* mac_);

  void removePeer(Peer* peer_);

  void removePeers();

  std::vector<Peer> getActivePeersWithRole(PeerRole role);

  std::vector<Peer> getActiveControllerPeers();

  std::vector<Peer> getActiveReceiverPeers();

  std::vector<Peer> getActivePeers();
  std::vector<Peer> getPeers();

  Peer* getActiveReceiverPeer();

  bool isPeerAdded(Peer* peer_);

  size_t size() const { return peersList.size(); }

  bool empty() const { return peersList.empty(); }

  void clear() { peersList.clear(); }

  Peer& operator[](size_t idx) { return peersList[idx]; }

  const Peer& operator[](size_t idx) const { return peersList[idx]; }
  auto begin() { return peersList.begin(); }
  auto end() { return peersList.end(); }

  auto begin() const { return peersList.begin(); }
  auto end() const { return peersList.end(); }

  void emplace_back(const Peer& peer) { peersList.emplace_back(peer); }
  Peer& back() { return peersList.back(); }

  const Peer& back() const { return peersList.back(); }

 private:
  std::vector<Peer> peersList;
};
extern Peers peers;
#endif  // PEERS_H