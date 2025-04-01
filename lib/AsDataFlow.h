#pragma once


template <typename Container>
class AsDataFlow {
	public:
		using value_type = typename Container::value_type;
		using iterator = typename Container::iterator;
		using const_iterator = typename Container::const_iterator;
	
		AsDataFlow(Container& container) : container_(container) {}
	
		iterator begin() {
            return container_.begin();
        }

		iterator end() { 
            return container_.end();
        }
	
		const_iterator begin() const {
            return container_.begin();
        }

		const_iterator end() const {
            return container_.end();
        }
	
	private:
		Container& container_;
};