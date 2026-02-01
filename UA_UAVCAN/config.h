
#ifndef UA_UAVCAN_CONFIG_H_
#define UA_UAVCAN_CONFIG_H_

#ifdef __cplusplus
extern "C" {
#endif

#define UA_CAN1_IFACE_MASK		(1)
#define UA_CAN2_IFACE_MASK		(1<<1)

#define UA_CANBUS_BITRATE		(1000000)

#define UA_NODEID_AC			(7)
#define UA_NODEID_GNSS			(11)
#define UA_NODEID_GNSS_B		(12)
#define UA_NODEID_GNSS_SDK		(13)
#define UA_BATTERY_LEFT         (20)
#define UA_BATTERY_RIGHT        (21)
#define UA_NODEID_VBASEBOARD	(25)
#define UA_NODEID_BABEL			(127)

/*
 * V
 *
 *
 * */
#define UA_NODEID_A30TR		(51)
#define UA_NODEID_ZT40		(52)
#define UA_NODEID_A10T		(53)
#define UA_NODEID_ZT30		(54)
#define UA_NODEID_A8mini    (55)
#define UA_NODEID_ZR30      (56)

#define UA_NODEID_GL60P		(60)
#define UA_NODEID_TH40C		(61)
#define UA_NODEID_SZY       (62)
#define UA_NODEID_HALYARD   (63)
#define UA_NODEID_EAYLOAD   (64)
#define UA_NODEID_AG600   	(65)

// 5 bits priority	= 0 ~ 31
#define UA_MSG_PRIO_TIMESYNC	(2)
#define UA_MSG_PRIO_NODESTATUS	(3)

// sensor bridge
#define SENSBR_NODE_ID_BIT_NUM  	(6)
#define SENSBR_NODE_ID_MASK  		((1 << SENSBR_NODE_ID_BIT_NUM) - 1)

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif /* UA_UAVCAN_CONFIG_H_ */
