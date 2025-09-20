// multithread_demo.cpp
// Compile: g++ -std=c++17 multithread_demo.cpp -pthread -O2
#include <iostream>
#include <thread>
#include <future>
#include <vector>
#include <chrono>
#include <mutex>
#include <condition_variable>
#include <memory>       // shared_ptr, make_shared
#include <utility>      // make_pair
#include <ctime>        // std::time_t, std::ctime
#include <sstream>

using namespace std::chrono_literals;

// ---------- Utility: thread-safe cout ----------
std::mutex cout_mtx;
void safe_print(const std::string& s) {
    std::lock_guard<std::mutex> lg(cout_mtx);
    std::cout << s << std::endl;
}

// ---------- Base/Derived example to show static_cast ----------
struct Base {
    virtual ~Base() = default;
    virtual void info() const { safe_print("Base::info"); }
};
struct Derived : Base {
    void info() const override { safe_print("Derived::info"); }
    void extra() const { safe_print("Derived::extra"); }
};

// ---------- Operation class (work unit) ----------
class Operation {
public:
    Operation(int id) : id_(id) {}

    // Simulate work: sleep, compute, return result
    int run_for_ms(int ms) {
        // Record start time (steady_clock for elapsed time)
        auto t0 = std::chrono::steady_clock::now();

        // Also print human readable time using ctime (system_clock)
        auto sys_now = std::chrono::system_clock::now();
        std::time_t start_time = std::chrono::system_clock::to_time_t(sys_now);
        {

            char buffer[255]; 
            ctime_s(buffer, sizeof(buffer), &start_time);
            std::ostringstream oss;
            oss << "Op " << id_ << " started at (human): " << std::string (buffer  , sizeof(buffer ) ) ; // ctime includes newline
            safe_print(oss.str());
        }

        // Simulate incremental work while demonstrating locking
        for (int i = 0; i < 3; ++i) {
            // sleep a bit to simulate workload
            std::this_thread::sleep_for(std::chrono::milliseconds(ms / 3));

            // Protected section: e.g., update shared resource or print
            {
                std::lock_guard<std::mutex> lg(cout_mtx);
                std::cout << "Op " << id_ << " progress " << (i + 1) << "/3 on thread "
                    << std::this_thread::get_id() << std::endl;
            }
        }

        // measure elapsed time
        auto t1 = std::chrono::steady_clock::now();
        auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(t1 - t0);

        {
            std::ostringstream oss;
            oss << "Op " << id_ << " finished in " << elapsed.count() << " ms";
            safe_print(oss.str());
        }
        return id_ * 100 + static_cast<int>(elapsed.count()); // some computed result
    }

private:
    int id_;
};

// ---------- Singleton Factory (thread-safe, Meyers' singleton) ----------
class OperationFactory {
public:
    // get singleton instance
    static OperationFactory& instance() {
        static OperationFactory inst; // local static ensures thread-safe init (C++11+)
        return inst;
    }

    // create an Operation shared_ptr
    std::shared_ptr<Operation> create(int id) {
        // Example of caching or additional logic could be added; returning new shared_ptr
        return std::make_shared<Operation>(id);
    }

private:
    OperationFactory() = default;
    ~OperationFactory() = default;
    OperationFactory(const OperationFactory&) = delete;
    OperationFactory& operator=(const OperationFactory&) = delete;
};

// ---------- Example function to run on a thread (uses unique_lock) ----------
void worker_with_condition(int id,
    std::shared_ptr<Operation> op,
    std::mutex& m,
    std::condition_variable& cv,
    bool& ready,
    std::promise<int> result_promise) {
    // Wait until ready is true (demo unique_lock + condition_variable)
        {
            std::unique_lock<std::mutex> ul(m); // unique_lock allows unlocking, waiting
            cv.wait(ul, [&ready]() { return ready; }); // lambda predicate avoids spurious wakeups
        } // unlock here

        // Now perform work. Use the Operation class
        int result = op->run_for_ms(450 + id * 50);

        // set result via promise (transfers to future)
        result_promise.set_value(result);
}

// ---------- Main demonstration ----------
int main() {
    safe_print("=== Multithreading & concurrency demo ===");

    // Prepare factory and create a shared_ptr<Operation>
    OperationFactory& factory = OperationFactory::instance();
    auto op0 = factory.create(1);
    auto op1 = factory.create(2);

    // Demonstrate static_cast: cast Base* (polymorphic) to Derived*
    std::shared_ptr<Base> base_ptr = std::make_shared<Derived>();
    base_ptr->info(); // virtual call to Derived::info
    // If we know it's Derived, static_cast can be used on raw pointers (careful!)
    Derived* dptr = static_cast<Derived*>(base_ptr.get());
    dptr->extra();

    // Use make_pair to return a pair (demo)
    auto p = std::make_pair(std::string("op_name"), 42);
    {
        std::ostringstream oss;
        oss << "make_pair demo: (" << p.first << ", " << p.second << ")";
        safe_print(oss.str());
    }

    // Vector to hold thread objects and futures
    std::vector<std::thread> threads;
    std::vector<std::future<int>> futures;

    // Shared condition variable and flag
    std::mutex cond_m;
    std::condition_variable cv;
    bool ready = false;

    // Launch two workers using std::promise/std::future (explicit)
    for (int i = 0; i < 2; ++i) {
        std::promise<int> prom;
        futures.push_back(prom.get_future()); // store future
        // choose operation instance per thread
        std::shared_ptr<Operation> op = (i == 0) ? op0 : op1;

        // move the promise into the thread function (by value)
        threads.emplace_back(worker_with_condition, i + 1, op, std::ref(cond_m), std::ref(cv), std::ref(ready), std::move(prom));
    }

    // Also demonstrate std::async + future (fire and forget-ish but returns future)
    auto async_future = std::async(std::launch::async, [&factory]() -> int {
        auto local_op = factory.create(99);
        return local_op->run_for_ms(300);
        });

    // Sleep a bit to show threads are waiting on condition-variable
    std::this_thread::sleep_for(500ms);
    safe_print("Main: notifying workers to start...");

    // Record time before notifying
    auto start_all = std::chrono::steady_clock::now();

    // notify workers
    {
        std::lock_guard<std::mutex> lk(cond_m);
        ready = true;
    }
    cv.notify_all();

    // Collect results from futures (explicit)
    for (size_t i = 0; i < futures.size(); ++i) {
        // You can wait() or get() - get() waits and returns the value
        try {
            int res = futures[i].get();
            std::ostringstream oss;
            oss << "Main: worker " << (i + 1) << " returned " << res;
            safe_print(oss.str());
        }
        catch (const std::exception& ex) {
            std::ostringstream oss;
            oss << "Exception from worker " << (i + 1) << ": " << ex.what();
            safe_print(oss.str());
        }
    }

    // join threads
    for (auto& t : threads) {
        if (t.joinable()) t.join();
    }

    // get async result and measure elapsed time for async
    int async_result = async_future.get();
    {
        std::ostringstream oss;
        oss << "Main: async task returned " << async_result;
        safe_print(oss.str());
    }

    // Measure total elapsed time since notify
    auto end_all = std::chrono::steady_clock::now();
    auto total_elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(end_all - start_all);
    {
        std::ostringstream oss;
        oss << "Total elapsed since notify_all: " << total_elapsed.count() << " ms";
        safe_print(oss.str());
    }

    // Demonstrate std::future with std::async and waiting for join times:
    // (Already used above; here's an example measuring how long waiting for future takes)
    {
        auto t0 = std::chrono::steady_clock::now();
        // Already got async_future earlier; for demo we'll create another quick one
        auto fut = std::async(std::launch::async, []() {
            std::this_thread::sleep_for(120ms);
            return 1;
            });
        int v = fut.get(); // blocks until ready
        auto t1 = std::chrono::steady_clock::now();
        auto elapsed_ms = std::chrono::duration_cast<std::chrono::milliseconds>(t1 - t0);
        std::ostringstream oss;
        oss << "Waiting for small async took " << elapsed_ms.count() << " ms (result=" << v << ")";
        safe_print(oss.str());
    }

    safe_print("=== Demo end ===");
    return 0;
}
