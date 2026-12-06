#pragma once

//
// == FAULT LIST == //
//
template <class FaultRecord>
void ember::fault::list<FaultRecord>::insert(FaultRecord& other) {
    if (_fqueue.empty()) {
        _fqueue.push_back(other);
    } else {
        auto pos = std::upper_bound(
            _fqueue.begin(), _fqueue.end(), other, 
        [](const FaultRecord& incoming, const FaultRecord& queued){
            return incoming.time() < queued.time();
        });
        _fqueue.insert(pos, other);
    }
}

template <class FaultRecord> 
void ember::fault::list<FaultRecord>::pop() {
    _fqueue.pop_front();
}

template <class FaultRecord>
FaultRecord& ember::fault::list<FaultRecord>::getHead() {
    return _fqueue.front();
}

template <class FaultRecord>
size_t ember::fault::list<FaultRecord>::size() const {
    return _fqueue.size();
}

template <class FaultRecord>
bool ember::fault::list<FaultRecord>::empty() const {
    return _fqueue.empty();
}

template <class FaultRecord> 
size_t ember::fault::list<FaultRecord>::clear() {
    size_t len = _fqueue.size();
    _fqueue.clear();
    return len;
}

template <class FaultRecord>
void ember::fault::list<FaultRecord>::print() const {
    for (size_t it = 0; it < _fqueue.size(); it++) {
        std::cout << _fqueue[it] << std::endl;
    }

    if (_fqueue.size() == 0) {
        std::cout << "<empty>" << std::endl;
    }
}

template <class FaultRecord> 
ember::fault::list<FaultRecord>::list() {
    clear();
}
