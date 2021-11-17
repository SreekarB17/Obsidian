#pragma once
#include "glm/glm.hpp"
#include <vector>

#include "obCore.h"
namespace ob
{
	// TODO: probably has at least 53 errors somehow
	// Base class of everything Obsidian uses that can have children and parents.
	class object {
	public:
		object();
		object(object* parent, std::vector<object> children);
		object(const object& oj);
		virtual object& operator=(const object& oj);
		virtual ~object();


		int get_child_count();
		check_return
		object* parent();
		int add_child(object* child);
		check_return
		object* get_child(int index);

	protected:
		object* _parent;
		std::vector<object*> _children;
		int _index_in_parents_children;
	};
}

