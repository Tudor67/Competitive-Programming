class ProductOfNumbers {
private:
    int currIndex;
    int lastZeroIndex;
    deque<pair<int, int>> dq;

public:
    ProductOfNumbers() {
        currIndex = -1;
        lastZeroIndex = -1;
    }
    
    void add(int num) {
        currIndex += 1;
        if(num == 0){
            lastZeroIndex = currIndex;
        }else if(num >= 2){
            dq.push_back({num, currIndex});
            if((int)dq.size() == 31){
                dq.pop_front();
            }
        }
    }
    
    int getProduct(int k) {
        int l = currIndex - k + 1;
        int r = currIndex;
        if(l <= lastZeroIndex){
            return 0;
        }
        int prod = 1;
        for(int i = (int)dq.size() - 1; i >= 0; --i){
            auto [num, index] = dq[i];
            if(l <= index){
                prod *= num;
            }else{
                break;
            }
        }
        return prod;
    }
};

/**
 * Your ProductOfNumbers object will be instantiated and called as such:
 * ProductOfNumbers* obj = new ProductOfNumbers();
 * obj->add(num);
 * int param_2 = obj->getProduct(k);
 */