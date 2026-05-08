package com.zen.citta

data class GraphNode(
    val id: String,
    val type: String,
    val isTop: Boolean,
    val fields: Map<String, Any> = emptyMap()
)

data class GraphEdge(
    val fromId: String,
    val toId: String,
    val slotName: String,
    val kind: String // "statement" or "value"
)

data class ProgramGraph(
    val sourceId: String?,
    val nodes: Map<String, GraphNode>,
    val edges: List<GraphEdge>
)

data class ZenValidationError(
    val severity: String, // "error" | "warning"
    val code: String,
    val blockId: String,
    val blockType: String,
    val message: String,
    val slotName: String? = null
)
