/*******************************************************************************
 Filename:       phy_profile.h

 Description:    Runtime PHY profiles for the Wi-SUN border router and router node.

                 A profile is the whole set of PHY dependent settings (PHY mode,
                 channel plan, channel masks, TX power, PAN ID, network name).
                 PHY_Profile_apply() writes it to cfg_props in one step, so a node
                 cannot end up with half of one PHY and half of another. Used by the
                 NCP vendor property SPINEL_PROP_VENDOR_PHY_PROFILE (wfanctl
                 "set NCP:PhyProfile").

                 Header only (static inline): it needs no extra source file in any
                 application build. Include application.h first, which defines
                 configurable_props_t.

 *******************************************************************************/

#ifndef PHY_PROFILE_H
#define PHY_PROFILE_H

#include <ctype.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

/*! Profile names accepted by wfanctl (case insensitive) */
#define PHY_PROFILE_NAME_FSK    "fsk"

/*! Option value that selects FSK in the option / MCS interface */
#define PHY_PROFILE_OPTION_FSK  0U

/*
 * The modes of the table. Each OFDM mode is one (option, MCS) pair of a Wi-SUN FAN
 * PhyModeID (PHY TPS 2V05 Table 20) whose channel plan is known. The order is the
 * index of PHY_Profile_table.
 */
typedef enum
{
    PHY_PROFILE_FSK = 0,        /*!< 2-FSK, PhyModeId 2, NA plan 1 (compile-time default) */
    PHY_PROFILE_OFDM_O1_MCS3,   /*!< option 1, MCS3, PhyModeId 35,  800 kbit/s */
    PHY_PROFILE_OFDM_O1_MCS4,   /*!< option 1, MCS4, PhyModeId 36, 1200 kbit/s */
    PHY_PROFILE_OFDM_O1_MCS5,   /*!< option 1, MCS5, PhyModeId 37, 1600 kbit/s */
    PHY_PROFILE_OFDM_O1_MCS6,   /*!< option 1, MCS6, PhyModeId 38, 2400 kbit/s */
    PHY_PROFILE_OFDM_O2_MCS4,   /*!< option 2, MCS4, PhyModeId 52,  600 kbit/s */
    PHY_PROFILE_OFDM_O2_MCS6,   /*!< option 2, MCS6, PhyModeId 54, 1200 kbit/s */
    PHY_PROFILE_COUNT
} PHY_Profile_Id;

/*! Result of requesting an OFDM MCS change while the network runs (rcp_host_request_ofdm_mcs).
 *  The answer of the RCP is not returned: it is applied by rcp_host_on_config_set_cnf(). */
typedef enum
{
    RCP_OFDM_MCS_SENT = 0,   /*!< request sent, cfg_props follows when the RCP answers */
    RCP_OFDM_MCS_NOT_OFDM,   /*!< the PHY is not OFDM, there is no MCS to change */
    RCP_OFDM_MCS_BUSY        /*!< the previous request has no answer yet */
} rcp_ofdm_mcs_result_e;

/*
 * Profile values. FSK is the compile-time default of the applications, kept here
 * as literals so that "fsk" restores it exactly even in a build whose boot default
 * is OFDM. OFDM and FSK values must match the application boot defaults
 * (ti_wisunfan_ofdm.h in the Linux host).
 */
#define PHY_PROFILE_REG_DOMAIN_NA           0x01U

#define PHY_PROFILE_FSK_PAN_ID                      0xABCDU
#define PHY_PROFILE_FSK_PHY_ID                      2U
#define PHY_PROFILE_FSK_OPERATING_MODE              OPERATING_MODE_1b
#define PHY_PROFILE_FSK_OPERATING_CLASS             1U
#define PHY_PROFILE_FSK_CHAN_PLAN                   0U
#define PHY_PROFILE_FSK_CHAN_PLAN_ID                255U
#define PHY_PROFILE_FSK_CH0_KHZ                     902200UL
#define PHY_PROFILE_FSK_SPACING_KHZ                 200U
#define PHY_PROFILE_FSK_NUM_CHANNELS                129U
#define PHY_PROFILE_FSK_VALID_CHANNELS              129U
#define PHY_PROFILE_FSK_TX_POWER_DBM                0
#define PHY_PROFILE_FSK_NETWORK_NAME                "Wi-SUN Network"

/* OFDM PAN settings shared by every OFDM mode. */
#define PHY_PROFILE_OFDM_PAN_ID                     0x0FD6U
#define PHY_PROFILE_OFDM_OPERATING_CLASS            0U
#define PHY_PROFILE_OFDM_CHAN_PLAN                  2U
#define PHY_PROFILE_OFDM_TX_POWER_DBM               (-20)
#define PHY_PROFILE_OFDM_NETWORK_NAME               "Wi-SUN OFDM"

/* North America channel plans (PHY TPS 2V05 Table 7). Every channel of the plan is enabled in
 * the channel lists, exactly as the first working OFDM network had it, so the stack has no
 * excluded channel to describe in its schedule information elements. (Table 8 of the specification
 * marks the last channel of each plan as not supported in its regulatory mask; that mask is left to
 * the operator: set the lists with NCP:UnicastChList and NCP:BroadcastChList.)
 *   option 1 (1094 kHz): plan 5, 903.2 MHz, 1200 kHz, 21 channels
 *   option 2 (552 kHz):  plan 4, 902.8 MHz,  800 kHz, 32 channels
 * The plan must be at least as wide as the signal, which both are. */
#define PHY_PROFILE_O1_CHAN_PLAN_ID                 5U
#define PHY_PROFILE_O1_CH0_KHZ                      903200UL
#define PHY_PROFILE_O1_SPACING_KHZ                  1200U
#define PHY_PROFILE_O1_NUM_CHANNELS                 21U
#define PHY_PROFILE_O1_VALID_CHANNELS               21U
#define PHY_PROFILE_O2_CHAN_PLAN_ID                 4U
#define PHY_PROFILE_O2_CH0_KHZ                      902800UL
#define PHY_PROFILE_O2_SPACING_KHZ                  800U
#define PHY_PROFILE_O2_NUM_CHANNELS                 32U
#define PHY_PROFILE_O2_VALID_CHANNELS               32U

typedef struct
{
    const char *name;
    uint8_t ofdmOption;     /*!< 0 for FSK, else 1 or 2 */
    uint8_t ofdmMcs;        /*!< OFDM MCS, unused for FSK */
    uint16_t panId;
    uint8_t phyId;
    uint8_t operatingClass;
    uint8_t operatingMode;
    uint8_t chanPlan;
    uint8_t chanPlanId;
    uint32_t ch0Khz;
    uint16_t spacingKhz;
    uint8_t numChannels;
    uint8_t validChannels;
    int8_t txPowerDbm;
    const char *networkName;
} PHY_Profile_Entry;

static const PHY_Profile_Entry PHY_Profile_table[PHY_PROFILE_COUNT] = {
    [PHY_PROFILE_FSK] = {
        PHY_PROFILE_NAME_FSK, PHY_PROFILE_OPTION_FSK, 0, PHY_PROFILE_FSK_PAN_ID, PHY_PROFILE_FSK_PHY_ID,
        PHY_PROFILE_FSK_OPERATING_CLASS, PHY_PROFILE_FSK_OPERATING_MODE, PHY_PROFILE_FSK_CHAN_PLAN,
        PHY_PROFILE_FSK_CHAN_PLAN_ID, PHY_PROFILE_FSK_CH0_KHZ, PHY_PROFILE_FSK_SPACING_KHZ,
        PHY_PROFILE_FSK_NUM_CHANNELS, PHY_PROFILE_FSK_VALID_CHANNELS, PHY_PROFILE_FSK_TX_POWER_DBM,
        PHY_PROFILE_FSK_NETWORK_NAME,
    },
    [PHY_PROFILE_OFDM_O1_MCS3] = {
        "ofdm-o1-mcs3", 1, 3, PHY_PROFILE_OFDM_PAN_ID, 35, PHY_PROFILE_OFDM_OPERATING_CLASS, OPERATING_MODE_1b,
        PHY_PROFILE_OFDM_CHAN_PLAN, PHY_PROFILE_O1_CHAN_PLAN_ID, PHY_PROFILE_O1_CH0_KHZ, PHY_PROFILE_O1_SPACING_KHZ,
        PHY_PROFILE_O1_NUM_CHANNELS, PHY_PROFILE_O1_VALID_CHANNELS, PHY_PROFILE_OFDM_TX_POWER_DBM,
        PHY_PROFILE_OFDM_NETWORK_NAME,
    },
    [PHY_PROFILE_OFDM_O1_MCS4] = {
        "ofdm-o1-mcs4", 1, 4, PHY_PROFILE_OFDM_PAN_ID, 36, PHY_PROFILE_OFDM_OPERATING_CLASS, OPERATING_MODE_1b,
        PHY_PROFILE_OFDM_CHAN_PLAN, PHY_PROFILE_O1_CHAN_PLAN_ID, PHY_PROFILE_O1_CH0_KHZ, PHY_PROFILE_O1_SPACING_KHZ,
        PHY_PROFILE_O1_NUM_CHANNELS, PHY_PROFILE_O1_VALID_CHANNELS, PHY_PROFILE_OFDM_TX_POWER_DBM,
        PHY_PROFILE_OFDM_NETWORK_NAME,
    },
    [PHY_PROFILE_OFDM_O1_MCS5] = {
        "ofdm-o1-mcs5", 1, 5, PHY_PROFILE_OFDM_PAN_ID, 37, PHY_PROFILE_OFDM_OPERATING_CLASS, OPERATING_MODE_1b,
        PHY_PROFILE_OFDM_CHAN_PLAN, PHY_PROFILE_O1_CHAN_PLAN_ID, PHY_PROFILE_O1_CH0_KHZ, PHY_PROFILE_O1_SPACING_KHZ,
        PHY_PROFILE_O1_NUM_CHANNELS, PHY_PROFILE_O1_VALID_CHANNELS, PHY_PROFILE_OFDM_TX_POWER_DBM,
        PHY_PROFILE_OFDM_NETWORK_NAME,
    },
    [PHY_PROFILE_OFDM_O1_MCS6] = {
        "ofdm-o1-mcs6", 1, 6, PHY_PROFILE_OFDM_PAN_ID, 38, PHY_PROFILE_OFDM_OPERATING_CLASS, OPERATING_MODE_1b,
        PHY_PROFILE_OFDM_CHAN_PLAN, PHY_PROFILE_O1_CHAN_PLAN_ID, PHY_PROFILE_O1_CH0_KHZ, PHY_PROFILE_O1_SPACING_KHZ,
        PHY_PROFILE_O1_NUM_CHANNELS, PHY_PROFILE_O1_VALID_CHANNELS, PHY_PROFILE_OFDM_TX_POWER_DBM,
        PHY_PROFILE_OFDM_NETWORK_NAME,
    },
    [PHY_PROFILE_OFDM_O2_MCS4] = {
        "ofdm-o2-mcs4", 2, 4, PHY_PROFILE_OFDM_PAN_ID, 52, PHY_PROFILE_OFDM_OPERATING_CLASS, OPERATING_MODE_1b,
        PHY_PROFILE_OFDM_CHAN_PLAN, PHY_PROFILE_O2_CHAN_PLAN_ID, PHY_PROFILE_O2_CH0_KHZ, PHY_PROFILE_O2_SPACING_KHZ,
        PHY_PROFILE_O2_NUM_CHANNELS, PHY_PROFILE_O2_VALID_CHANNELS, PHY_PROFILE_OFDM_TX_POWER_DBM,
        PHY_PROFILE_OFDM_NETWORK_NAME,
    },
    [PHY_PROFILE_OFDM_O2_MCS6] = {
        "ofdm-o2-mcs6", 2, 6, PHY_PROFILE_OFDM_PAN_ID, 54, PHY_PROFILE_OFDM_OPERATING_CLASS, OPERATING_MODE_1b,
        PHY_PROFILE_OFDM_CHAN_PLAN, PHY_PROFILE_O2_CHAN_PLAN_ID, PHY_PROFILE_O2_CH0_KHZ, PHY_PROFILE_O2_SPACING_KHZ,
        PHY_PROFILE_O2_NUM_CHANNELS, PHY_PROFILE_O2_VALID_CHANNELS, PHY_PROFILE_OFDM_TX_POWER_DBM,
        PHY_PROFILE_OFDM_NETWORK_NAME,
    },
};

/* Sets channels 0..count-1 in a channel bitmap and clears the rest */
static inline void PHY_Profile_fillMask(uint8_t *mask, size_t maskSize, uint8_t count)
{
    uint8_t channel;

    memset(mask, 0, maskSize);
    for (channel = 0; channel < count; channel++)
    {
        mask[channel / 8U] |= (uint8_t)(1U << (channel % 8U));
    }
}

static inline bool PHY_Profile_nameEquals(const char *a, const char *b)
{
    while ((*a != '\0') && (*b != '\0'))
    {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b))
        {
            return (false);
        }
        a++;
        b++;
    }

    return ((*a == '\0') && (*b == '\0'));
}

/*!
 * @brief Looks up a profile by name.
 *
 * @param[in]  name  profile name, case insensitive
 * @param[out] id    receives the profile
 * @return true when the name is known
 */
static inline bool PHY_Profile_find(const char *name, PHY_Profile_Id *id)
{
    uint8_t index;

    if ((name == NULL) || (id == NULL))
    {
        return (false);
    }

    for (index = 0; index < (uint8_t)PHY_PROFILE_COUNT; index++)
    {
        if (PHY_Profile_nameEquals(name, PHY_Profile_table[index].name))
        {
            *id = (PHY_Profile_Id)index;
            return (true);
        }
    }

    return (false);
}

/*! @brief Returns the name of a profile, or NULL for an invalid id. */
static inline const char *PHY_Profile_getName(PHY_Profile_Id id)
{
    if ((unsigned)id >= (unsigned)PHY_PROFILE_COUNT)
    {
        return (NULL);
    }

    return (PHY_Profile_table[id].name);
}

/*!
 * @brief Applies a profile to cfg_props.
 *
 * Sets every PHY dependent field and leaves everything else untouched.
 * Refuses (returns false) when the stack is up, because the RCP and the
 * nanostack have already read the old PHY.
 *
 * @param[in,out] props       configuration to modify
 * @param[in]     id          profile to apply
 * @param[in]     isStackUp   true when the interface or stack is already up
 * @return true when applied
 */
static inline bool PHY_Profile_apply(configurable_props_t *props, PHY_Profile_Id id, bool isStackUp)
{
    const PHY_Profile_Entry *entry;

    if ((props == NULL) || ((unsigned)id >= (unsigned)PHY_PROFILE_COUNT) || isStackUp)
    {
        return (false);
    }

    entry = &PHY_Profile_table[id];

    props->pan_id = entry->panId;
    props->config_reg_domain = PHY_PROFILE_REG_DOMAIN_NA;
    props->config_phy_id = entry->phyId;
    props->operating_class = entry->operatingClass;
    props->operating_mode = entry->operatingMode;
    props->config_chan_plan = entry->chanPlan;
    props->config_chan_plan_id = entry->chanPlanId;
    props->ch0_center_frequency = entry->ch0Khz;
    props->config_channel_spacing = entry->spacingKhz;
    props->config_number_of_channels = entry->numChannels;
    props->phyTxPower = entry->txPowerDbm;

    /* Every channel list follows the plan, so none keeps channels of the
     * previous PHY. The regulatory list is only used outside NA, but is kept
     * in step so a later region change starts from a valid mask. */
    PHY_Profile_fillMask(props->uc_channel_list, sizeof(props->uc_channel_list), entry->validChannels);
    PHY_Profile_fillMask(props->bc_channel_list, sizeof(props->bc_channel_list), entry->validChannels);
    PHY_Profile_fillMask(props->async_channel_list, sizeof(props->async_channel_list), entry->validChannels);
    PHY_Profile_fillMask(props->regulatory_channel_list, sizeof(props->regulatory_channel_list),
                         entry->validChannels);

    strncpy(props->network_name, entry->networkName, sizeof(props->network_name) - 1U);
    props->network_name[sizeof(props->network_name) - 1U] = '\0';

#ifdef WISUN_FAN_CORE_1_1
    /* The PHY operating mode IE advertises this list, it must follow the PHY */
    props->mdr_enable = 0;
    props->num_phy_mode = 1;
    memset(props->Phy_Mode_Id, 0, sizeof(props->Phy_Mode_Id));
    props->Phy_Mode_Id[0] = entry->phyId;
#endif

    return (true);
}

/*!
 * @brief Returns the profile that matches the current cfg_props.
 *
 * @param[in]  props  configuration to inspect
 * @param[out] id     receives the profile
 * @return false when the settings match no profile (custom PHY)
 */
static inline bool PHY_Profile_identify(const configurable_props_t *props, PHY_Profile_Id *id)
{
    uint8_t index;

    if ((props == NULL) || (id == NULL))
    {
        return (false);
    }

    for (index = 0; index < (uint8_t)PHY_PROFILE_COUNT; index++)
    {
        const PHY_Profile_Entry *entry = &PHY_Profile_table[index];

        if ((props->config_phy_id == entry->phyId) && (props->config_chan_plan_id == entry->chanPlanId) &&
            (props->config_chan_plan == entry->chanPlan) && (props->ch0_center_frequency == entry->ch0Khz) &&
            (props->config_channel_spacing == entry->spacingKhz) &&
            (props->config_number_of_channels == entry->numChannels))
        {
            *id = (PHY_Profile_Id)index;
            return (true);
        }
    }

    return (false);
}

/*
 * Option / MCS interface (wfanctl "set NCP:OfdmOption" and "set NCP:OfdmMcs").
 *
 * The modes of the table are the only valid (option, MCS) pairs, so a change is
 * checked against the table and never leaves a pair that does not exist: an option
 * change that cannot keep the MCS moves to the highest MCS of the new option, and an
 * MCS change that the current option does not offer is refused.
 */

/*! @brief Finds the mode of an (option, MCS) pair. Option 0 is FSK, whose MCS is 0. */
static inline bool PHY_Profile_findMode(uint8_t option, uint8_t mcs, PHY_Profile_Id *id)
{
    uint8_t index;

    if (id == NULL)
    {
        return (false);
    }

    for (index = 0; index < (uint8_t)PHY_PROFILE_COUNT; index++)
    {
        const PHY_Profile_Entry *entry = &PHY_Profile_table[index];

        if ((entry->ofdmOption == option) && (entry->ofdmMcs == mcs))
        {
            *id = (PHY_Profile_Id)index;
            return (true);
        }
    }

    return (false);
}

/*! @brief True for an option the table has: 0 (FSK) or an OFDM option with at least one mode. */
static inline bool PHY_Profile_isOption(uint8_t option)
{
    uint8_t index;

    for (index = 0; index < (uint8_t)PHY_PROFILE_COUNT; index++)
    {
        if (PHY_Profile_table[index].ofdmOption == option)
        {
            return (true);
        }
    }

    return (false);
}

/*! @brief Returns the highest MCS the table offers for an option, or false when there is none. */
static inline bool PHY_Profile_highestMcs(uint8_t option, uint8_t *mcs)
{
    uint8_t index;
    bool    isFound = false;

    if (mcs == NULL)
    {
        return (false);
    }

    for (index = 0; index < (uint8_t)PHY_PROFILE_COUNT; index++)
    {
        const PHY_Profile_Entry *entry = &PHY_Profile_table[index];

        if ((entry->ofdmOption == option) && (!isFound || (entry->ofdmMcs > *mcs)))
        {
            *mcs    = entry->ofdmMcs;
            isFound = true;
        }
    }

    return (isFound);
}

/*!
 * @brief Option and MCS of the PHY that cfg_props describes.
 *
 * @return false when cfg_props matches no mode (custom PHY); option and MCS are then 0
 */
static inline bool PHY_Profile_getOptionMcs(const configurable_props_t *props, uint8_t *option, uint8_t *mcs)
{
    PHY_Profile_Id id;

    if ((option == NULL) || (mcs == NULL))
    {
        return (false);
    }

    *option = 0;
    *mcs    = 0;
    if (!PHY_Profile_identify(props, &id))
    {
        return (false);
    }

    *option = PHY_Profile_table[id].ofdmOption;
    *mcs    = PHY_Profile_table[id].ofdmMcs;
    return (true);
}

/*!
 * @brief Selects the OFDM option (0 = FSK), keeping the MCS when the option offers it.
 *
 * @return false for an unknown option, or when the interface is already up
 */
static inline bool PHY_Profile_setOption(configurable_props_t *props, uint8_t option, bool isStackUp)
{
    PHY_Profile_Id id;
    uint8_t        option_now;
    uint8_t        mcs_now;
    uint8_t        mcs;

    (void)PHY_Profile_getOptionMcs(props, &option_now, &mcs_now);

    if (option == PHY_PROFILE_OPTION_FSK)
    {
        mcs = 0;
    }
    else if (!PHY_Profile_findMode(option, mcs_now, &id))
    {
        /* The current MCS does not exist in the new option: take its fastest one. */
        if (!PHY_Profile_highestMcs(option, &mcs))
        {
            return (false);
        }
    }
    else
    {
        mcs = mcs_now;
    }

    return (PHY_Profile_findMode(option, mcs, &id) && PHY_Profile_apply(props, id, isStackUp));
}

/*!
 * @brief Selects the MCS inside the current OFDM option.
 *
 * @return false when the current PHY is not OFDM, the option has no such MCS, or the interface is up
 */
static inline bool PHY_Profile_setMcs(configurable_props_t *props, uint8_t mcs, bool isStackUp)
{
    PHY_Profile_Id id;
    uint8_t        option_now;
    uint8_t        mcs_now;

    if (!PHY_Profile_getOptionMcs(props, &option_now, &mcs_now) || (option_now == PHY_PROFILE_OPTION_FSK))
    {
        return (false);
    }

    return (PHY_Profile_findMode(option_now, mcs, &id) && PHY_Profile_apply(props, id, isStackUp));
}

/*!
 * @brief Moves a running OFDM node to another MCS of its current option, touching nothing else.
 *
 * Unlike PHY_Profile_apply() this writes only what depends on the MCS: the PhyModeID and the PHY
 * operating mode IE list. The PAN ID, network name, TX power, channel plan and channel lists stay as
 * they are, so a change while the network runs cannot undo what the operator set after choosing the
 * mode (for example a raised TX power or an excluded channel).
 *
 * Valid only for a mode of the table (a custom PHY is refused): the option must offer the MCS.
 *
 * @return false when the PHY is not a table mode, is FSK, or the option has no such MCS
 */
static inline bool PHY_Profile_setMcsOnly(configurable_props_t *props, uint8_t mcs)
{
    PHY_Profile_Id id;
    uint8_t        option;
    uint8_t        mcs_now;

    if ((props == NULL) || !PHY_Profile_getOptionMcs(props, &option, &mcs_now) || (option == PHY_PROFILE_OPTION_FSK) ||
        !PHY_Profile_findMode(option, mcs, &id))
    {
        return (false);
    }

    props->config_phy_id = PHY_Profile_table[id].phyId;
#ifdef WISUN_FAN_CORE_1_1
    /* The PHY operating mode IE advertises this list, it must follow the PHY id */
    props->Phy_Mode_Id[0] = PHY_Profile_table[id].phyId;
#endif

    return (true);
}

#endif /* PHY_PROFILE_H */
