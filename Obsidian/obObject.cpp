#include "obObject.h"


namespace ob {
	object::object() {
		_parent = nullptr;
		_children = std::vector<object*>(0);
		_index_in_parents_children = 0;
	}
	
	object::object(object* parent, std::vector<object> children) {// : _children(children)
		parent->add_child(this);
	}

	object::object(const object& oj) {
		
		_children.clear();
		_children.reserve(oj._children.size());
		std::copy(oj._children.begin(), oj._children.end(), _children.begin());
		if (oj._parent != nullptr)
			oj._parent->add_child(this);
		else {
			_parent = nullptr;
			_index_in_parents_children = 0;
		}
		
	}


	object& object::operator=(const object& oj) {
		_children.clear();
		_children.reserve(oj._children.size());
		std::copy(oj._children.begin(), oj._children.end(), _children.begin());
		_parent = oj._parent;
		return *this;
	}

	object::~object() {
		for (int i = 0; i < _children.size(); i++) {
			_children[i]->~object();
			_children.clear();
		}
		if (_parent != nullptr) {
			_parent->_children.erase(_parent->_children.begin() + _index_in_parents_children);
		}
	}

	int object::get_child_count() {
		return (int)_children.size();
	}

	check_return
	object* object::parent() {
		return _parent;
	}

	int object::add_child(object* child) {
		int g = (int)_children.size();
		_children.push_back(child);
		child->_index_in_parents_children = g;
		child->_parent = this;
		return g;
	}

	check_return
	object* object::get_child(int index) {
		if (index < _children.size() && index >= 0)
			return _children[index];
		else
			return nullptr;
	}
}
