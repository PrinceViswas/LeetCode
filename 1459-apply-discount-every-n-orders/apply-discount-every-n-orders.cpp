class Cashier {
private:
    int n;
    int discount;
    long long customerCount = 0;
    unordered_map<int, int> priceOf;

public:
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices)
        : n(n), discount(discount) {
        priceOf.reserve(products.size());
        for (size_t i = 0; i < products.size(); ++i) {
            priceOf[products[i]] = prices[i];
        }
    }

    double getBill(vector<int> product, vector<int> amount) {
        long long subtotal = 0;
        for (size_t i = 0; i < product.size(); ++i) {
            subtotal += static_cast<long long>(amount[i]) * priceOf[product[i]];
        }

        ++customerCount;
        double total = static_cast<double>(subtotal);
        if (customerCount % n == 0) {
            total *= (100.0 - discount) / 100.0;
        }
        return total;
    }
};