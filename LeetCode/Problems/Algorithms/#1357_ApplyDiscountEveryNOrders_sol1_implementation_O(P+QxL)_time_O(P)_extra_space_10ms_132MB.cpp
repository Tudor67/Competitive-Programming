class Cashier {
private:
    unordered_map<int, int> idToPrice;
    int customer;
    int n;
    int discount;

public:
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {
        for(int i = 0; i < (int)products.size(); ++i){
            this->idToPrice[products[i]] = prices[i];
        }
        this->customer = 0;
        this->n = n;
        this->discount = discount;
    }
    
    double getBill(vector<int> product, vector<int> amount) {
        customer += 1;

        int cost = 0;
        for(int i = 0; i < (int)product.size(); ++i){
            cost += (amount[i] * idToPrice[product[i]]);
        }

        if(customer % n == 0){
            return cost * ((100.0 - discount) / 100.0);
        }

        return cost;
    }
};

/**
 * Your Cashier object will be instantiated and called as such:
 * Cashier* obj = new Cashier(n, discount, products, prices);
 * double param_1 = obj->getBill(product,amount);
 */