package com.zen.citta

object ProgramValidator {
    // ⛩️ SSOT: Các khối lệnh gây xung đột cổng (Chỉ khối Động cơ)
    private val PORT_CONFLICT_BLOCK_TYPES = setOf("kernel_port_move", "kernel_servo")
    
    // ⛩️ SSOT: Ranh giới Segment — Các khối lệnh xóa toàn bộ đếm cổng (VD: chờ, dừng tất cả)
    private val SEGMENT_RESET_ALL = setOf("kernel_wait", "kernel_stop_all")
    
    // ⛩️ SSOT: Ranh giới Segment — Các khối lệnh xóa một cổng cụ thể (VD: dừng một cổng)
    private val SEGMENT_RESET_PORT = setOf("kernel_port_stop")
    
    // Whitelist: Chỉ khối Động cơ được phép chui vào hàm định nghĩa hành động
    private val ACTION_DEFINE_ALLOWED = setOf("kernel_port_move", "kernel_port_stop", "kernel_stop_all", "kernel_servo")

    /**
     * Kiểm tra toàn bộ AST (ProgramGraph) của bọn trẻ để ngăn chúng làm hỏng hệ thống
     * Pure Function: Không đụng chạm UI, chỉ phân tích dữ liệu Toán học đồ thị
     */
    fun validateProgram(graph: ProgramGraph): List<ZenValidationError> {
        val errors = mutableListOf<ZenValidationError>()

        // C1 - Bắt buộc phải có điểm mồi (Hat block)
        if (graph.sourceId == null) {
            errors.add(ZenValidationError(
                severity = "error",
                code = "SOURCE_MISSING",
                blockId = "",
                blockType = "workspace",
                message = "Chương trình chưa có khối bắt đầu (kernel_start). Hãy thêm khối 'Khi bắt đầu'."
            ))
        }

        // Kiểm tra thân của Hàm định nghĩa hành động (chỉ được phép xài Motor)
        checkActionDefineBody(graph, errors)
        
        // Cảnh báo đỏ nếu gửi 2 lệnh trái chiều vào cùng 1 cổng động cơ mà không có 'chờ'
        checkDuplicatePorts(graph, errors)

        return errors
    }

    private fun checkActionDefineBody(graph: ProgramGraph, errors: MutableList<ZenValidationError>) {
        graph.nodes.values.forEach { node ->
            if (node.type == "action_define" || node.type == "action_define_custom") {
                val bodyEdge = graph.edges.find { it.fromId == node.id && it.slotName == "DO" }
                if (bodyEdge != null) {
                    walkActionBody(bodyEdge.toId, node.id, node.type, graph, errors)
                }
            }
        }
    }

    private fun walkActionBody(nodeId: String, parentId: String, parentType: String, graph: ProgramGraph, errors: MutableList<ZenValidationError>) {
        val node = graph.nodes[nodeId] ?: return

        if (!ACTION_DEFINE_ALLOWED.contains(node.type)) {
            errors.add(ZenValidationError(
                severity = "error",
                code = "ACTION_DEFINE_BODY",
                blockId = node.id,
                blockType = node.type,
                message = "Khối \"${node.type}\" không được phép bên trong định nghĩa hành động. Cấm logic ngữ nghĩa ở đây."
            ))
        }

        val nextEdge = graph.edges.find { it.fromId == nodeId && it.slotName == "__next__" }
        if (nextEdge != null) {
            walkActionBody(nextEdge.toId, parentId, parentType, graph, errors)
        }
    }

    private fun checkDuplicatePorts(graph: ProgramGraph, errors: MutableList<ZenValidationError>) {
        graph.nodes.values.filter { it.isTop }.forEach { node ->
            scanChainForDuplicatePorts(node.id, graph, errors, node.type)
        }
    }

    private fun scanChainForDuplicatePorts(startId: String, graph: ProgramGraph, errors: MutableList<ZenValidationError>, context: String) {
        val portsInChain = mutableMapOf<String, Int>()
        var currentId: String? = startId

        while (currentId != null) {
            val node = graph.nodes[currentId] ?: break

            // Ranh giới: Xóa hết nếu gặp Wait hoặc Stop All
            if (SEGMENT_RESET_ALL.contains(node.type)) {
                portsInChain.clear()
            }

            // Ranh giới: Xóa một cổng nếu gặp Port Stop
            if (SEGMENT_RESET_PORT.contains(node.type)) {
                val port = node.fields["PORT"]?.toString()
                if (port != null) portsInChain.remove(port)
            }

            // Ghi nhận cổng sử dụng
            if (PORT_CONFLICT_BLOCK_TYPES.contains(node.type)) {
                val port = node.fields["PORT"]?.toString()
                if (port != null) {
                    val count = (portsInChain[port] ?: 0) + 1
                    portsInChain[port] = count
                    if (count == 2) {
                        errors.add(ZenValidationError(
                            severity = "error",
                            code = "DUPLICATE_PORT",
                            blockId = node.id,
                            blockType = node.type,
                            message = "Cổng $port dùng $count lần trong một đoạn mạch — có thể gây xung đột tín hiệu và hỏng phần cứng."
                        ))
                    }
                }
            }

            // Đệ quy vào các nhánh rẽ
            val slotEdges = graph.edges.filter { it.fromId == currentId && it.kind == "statement" && it.slotName != "__next__" }
            for (se in slotEdges) {
                scanChainForDuplicatePorts(se.toId, graph, errors, "$context -> ${node.type}")
            }

            // Trôi theo trục dòng chảy
            val nextEdge = graph.edges.find { it.fromId == currentId && it.slotName == "__next__" }
            currentId = nextEdge?.toId
        }
    }
}
