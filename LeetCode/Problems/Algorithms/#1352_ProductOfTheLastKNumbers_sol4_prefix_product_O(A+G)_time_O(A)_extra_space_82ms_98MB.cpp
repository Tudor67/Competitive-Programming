class ProductOfNumbers {
private:
    vector<int> prefProd;

public:
    ProductOfNumbers() {
        
    }
    
    void add(int num) {
        if(num == 0){
            prefProd.clear();
        }else if(prefProd.empty()){
            prefProd.push_back(num);
        }else{
            prefProd.push_back(prefProd.back() * num);
        }
    }
    
    int getProduct(int k) {
        if(k > (int)prefProd.size()){
            return 0;
        }
        if(k == (int)prefProd.size()){
            return prefProd.back();
        }
        return prefProd.back() / prefProd[(int)prefProd.size() - 1 - k];
    }
};

/**
 * Your ProductOfNumbers object will be instantiated and called as such:
 * ProductOfNumbers* obj = new ProductOfNumbers();
 * obj->add(num);
 * int param_2 = obj->getProduct(k);
 */