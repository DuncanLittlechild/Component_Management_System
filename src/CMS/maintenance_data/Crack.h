#ifndef DL_COMPONENT_MANAGEMENT_SYSTEM_CRACK_H
#define DL_COMPONENT_MANAGEMENT_SYSTEM_CRACK_H

/*
Stores data about an individual crack in the component.
The data contained here should alloiw the relevnt
strategy to determine if maintenance is needed and
how urgently it is required.
*/

class Crack {
public:
    Crack() = delete;
    Crack(double sizeNm, int h)
        : hoursSinceObserved{h}
        , lastSizeObservedNm{sizeNm}
    {}

    // Records a new crack observation. sizeNm is the
    // crack's size in nM, and h is the hours since this
    // observation occurred. By default, this is zero.
    void NewObservation(double sizeNm, int h = 0);
    void UpdateHoursSinceObserved(int h) { hoursSinceObserved += h; }

    int GetHoursSinceObserved() { return hoursSinceObserved; }
    double GetLastSizeObserved() { return lastSizeObservedNm; }
private:
    int hoursSinceObserved{};
    double lastSizeObservedNm {};
};

#endif // DL_COMPONENT_MANAGEMENT_SYSTEM_CRACK_H
